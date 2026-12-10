#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "utils.h"
#include <stddef.h>

int no_deleted_registers = NO_DELETED_REGISTERS;

void replaceExtensionByIdx(const char *fileName, char *indexName) {
    if (!fileName || !indexName) return;

    strcpy(indexName, fileName);
    char *dot = strrchr(indexName, '.');
    if (dot != NULL) {
        strcpy(dot, ".idx");
    } else {
        strcat(indexName, ".idx");
    }
}

bool createTable(const char *tableName) {
    FILE *archivo;
    char indexName[256];

    if (tableName == NULL) {
        return false;
    }

    archivo = fopen(tableName, "rb");
    if (archivo != NULL) {
        fclose(archivo);
    } else {
        int header = NO_DELETED_REGISTERS;
        archivo = fopen(tableName, "wb");
        if (archivo == NULL) {
            perror("Error al crear el fichero de datos");
            return false;
        }
        fwrite(&header, sizeof(int), 1, archivo);
        fclose(archivo);
    }

    /* Crear también el fichero de índice asociado */
    replaceExtensionByIdx(tableName, indexName);
    return createIndex(indexName);
}

bool createIndex(const char *indexName) {
    FILE *archivo;

    if (indexName == NULL) {
        return false;
    }

    archivo = fopen(indexName, "rb");
    if (archivo != NULL) {
        fclose(archivo);
        return true;
    } else {
        int header = -1;
        int deletedHeader = NO_DELETED_REGISTERS;
        archivo = fopen(indexName, "wb");
        if (archivo == NULL) {
            perror("Error al crear el fichero de índice");
            return false;
        }
        fwrite(&header, sizeof(int), 1, archivo);        /* rootId */
        fwrite(&deletedHeader, sizeof(int), 1, archivo); /* firstDeleted */
        fclose(archivo);
    }

    return true;
}

void printnode(size_t _level, size_t level,
               FILE *indexFileHandler, int node_id, char side) {
    Node node;
    size_t i;
    long pos;

    if (node_id == -1 || _level > level) {
        return;
    }

    pos = (long)node_id * sizeof(Node) + INDEX_HEADER_SIZE;
    if (fseek(indexFileHandler, pos, SEEK_SET) != 0) {
        return;
    }
    if (fread(&node, sizeof(Node), 1, indexFileHandler) != 1) {
        return;
    }

    for (i = 0; i < _level; i++) {
        printf("   ");
    }

    if (_level > 0) {
        printf("%c ", side);
    }

    printf("%.*s (%d): %d\n", PK_SIZE, node.book_id, node_id, node.offset);

    if (_level < level) {
        printnode(_level + 1, level, indexFileHandler, node.left, 'l');
        printnode(_level + 1, level, indexFileHandler, node.right, 'r');
    }
}

void printTree(size_t level, const char *indexName) {
    int rootId = -1;
    FILE *f = fopen(indexName, "rb");
    if (!f) {
        perror("Error al abrir el fichero de índice");
        return;
    }

    if (fread(&rootId, sizeof(int), 1, f) != 1 || rootId == -1) {
        fclose(f);
        return;
    }

    printnode(0, level, f, rootId, ' ');

    fclose(f);
}

bool findKey(const char *book_id, const char *indexName,
             int *nodeIDOrDataOffset) {
    FILE *fp = fopen(indexName, "rb");
    int currId = -1;
    int parentId = -1;
    Node currNode;

    if (!fp) {
        if (nodeIDOrDataOffset) *nodeIDOrDataOffset = -1;
        return false;
    }

    if (fread(&currId, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        if (nodeIDOrDataOffset) *nodeIDOrDataOffset = -1;
        return false;
    }

    while (currId != -1) {
        long pos = (long)currId * sizeof(Node) + INDEX_HEADER_SIZE;
        if (fseek(fp, pos, SEEK_SET) != 0 ||
            fread(&currNode, sizeof(Node), 1, fp) != 1) {
            break;
        }

        int cmp = strncmp(book_id, currNode.book_id, PK_SIZE);
        if (cmp == 0) {
            /* Clave encontrada: devolvemos su offset en el fichero de datos */
            if (nodeIDOrDataOffset) *nodeIDOrDataOffset = currNode.offset;
            fclose(fp);
            return true;
        }

        parentId = currId;
        currId = (cmp < 0) ? currNode.left : currNode.right;
    }

    /* No encontrada: devolvemos el ID del nodo padre donde debe colgar */
    if (nodeIDOrDataOffset) *nodeIDOrDataOffset = parentId;
    fclose(fp);
    return false;
}

bool addIndexEntry(char *book_id, int bookOffset, char const *indexName) {
    int parentId = -1;
    int rootId = -1;
    int firstDeleted = NO_DELETED_REGISTERS;

    int newNodeId;
    long newNodePos;
    int nextDeleted = NO_DELETED_REGISTERS;

    Node newNode;
    Node parentNode;
    long parentPos;

    FILE *fp = NULL;

    if (findKey(book_id, indexName, &parentId)) {
        return false;
    }

    fp = fopen(indexName, "rb+");
    if (!fp) {
        perror("Error al abrir el fichero de índice");
        return false;
    }

    if (fread(&rootId, sizeof(int), 1, fp) != 1 ||
        fread(&firstDeleted, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return false;
    }

    /* Reutilizando borrados si los hay para la posición del nuevo nodo */
    if (firstDeleted != NO_DELETED_REGISTERS) {
        newNodeId = firstDeleted;
        newNodePos = (long)newNodeId * sizeof(Node) + INDEX_HEADER_SIZE;

        fseek(fp, newNodePos+offsetof(Node, left), SEEK_SET);
        fread(&nextDeleted, sizeof(int), 1, fp);

        fseek(fp, sizeof(int), SEEK_SET);
        fwrite(&nextDeleted, sizeof(int), 1, fp);
    } else {
        fseek(fp, 0, SEEK_END);
        newNodePos = ftell(fp);
        if (newNodePos == -1L) {
            perror("Error de ftell");
            fclose(fp);
            return false;
        }
        newNodeId = (int)((newNodePos - INDEX_HEADER_SIZE) / sizeof(Node));
    }

    /* Inicializa nuevo nodo */
    memset(&newNode, 0, sizeof(Node));
    memcpy(newNode.book_id, book_id, PK_SIZE);
    newNode.left = -1;
    newNode.right = -1;
    newNode.parent = parentId;
    newNode.offset = bookOffset;

    fseek(fp, newNodePos, SEEK_SET);
    fwrite(&newNode, sizeof(Node), 1, fp);

    /* Enlazar el nodo en el árbol (como raíz o como hijo del padre) */
    if (rootId == -1) {
        fseek(fp, 0, SEEK_SET);
        fwrite(&newNodeId, sizeof(int), 1, fp);
    } else {
        parentPos = (long)parentId * sizeof(Node) + INDEX_HEADER_SIZE;

        fseek(fp, parentPos, SEEK_SET);
        fread(&parentNode, sizeof(Node), 1, fp);

        if (strncmp(book_id, parentNode.book_id, PK_SIZE) < 0) {
            parentNode.left = newNodeId;
        } else {
            parentNode.right = newNodeId;
        }

        fseek(fp, parentPos, SEEK_SET);
        fwrite(&parentNode, sizeof(Node), 1, fp);
    }

    fclose(fp);
    return true;
}

bool addTableEntry(Book *book, const char *dataName,
                   const char *indexName) {
    int dummyOffset = -1;
    int currOffset = NO_DELETED_REGISTERS;

    int lenTitle, neededSize, bookOffset = -1;
    int prevOffset = -1;

    int nextDeleted, availSize;
    int remaining, newNext, newDeletedPos;

    FILE *fp = NULL;

    if (!book || !dataName || !indexName) {
        return false;
    }

    /* 1. Comprobar si la clave ya existe en el índice */
    if (findKey(book->book_id, indexName, &dummyOffset)) {
        fprintf(stderr, "Error: la clave %.*s ya existe en la tabla.\n", PK_SIZE, book->book_id);
        return false;
    }

    fp = fopen(dataName, "rb+");
    if (!fp) {
        perror("Error al abrir el fichero de datos");
        return false;
    }

    if (fread(&currOffset, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return false;
    }

    lenTitle = (int)book->title_len;
    neededSize = PK_SIZE + (int)sizeof(int) + lenTitle;

    /* Buscar espacio en la lista de registros borrados */
    while (currOffset != NO_DELETED_REGISTERS) {
        nextDeleted = NO_DELETED_REGISTERS;
        availSize = 0;

        fseek(fp, currOffset, SEEK_SET);
        if (fread(&nextDeleted, sizeof(int), 1, fp) != 1 ||
            fread(&availSize, sizeof(int), 1, fp) != 1) {
            break;
        }

        if (availSize >= neededSize) {
            bookOffset = currOffset;
            remaining = availSize - neededSize;

            /* Si sobra espacio suficiente para mantener otro registro borrado (mín. 8 bytes) */
            if (remaining >= (int)(2 * sizeof(int))) {
                newDeletedPos = currOffset + neededSize;
                fseek(fp, newDeletedPos, SEEK_SET);
                fwrite(&nextDeleted, sizeof(int), 1, fp);
                fwrite(&remaining, sizeof(int), 1, fp);
                newNext = newDeletedPos;
            } else {
                newNext = nextDeleted;
            }

            /* Actualizar puntero del nodo borrado anterior o de la cabecera */
            if (prevOffset == -1) {
                fseek(fp, 0, SEEK_SET);
                fwrite(&newNext, sizeof(int), 1, fp);
            } else {
                fseek(fp, prevOffset, SEEK_SET);
                fwrite(&newNext, sizeof(int), 1, fp);
            }
            break;
        }

        prevOffset = currOffset;
        currOffset = nextDeleted;
    }

    /* Si no se encontró hueco válido, insertar al final del fichero */
    if (bookOffset == -1) {
        fseek(fp, 0, SEEK_END);
        bookOffset = (int)ftell(fp);
    } else {
        fseek(fp, bookOffset, SEEK_SET);
    }

    /* Escribir registro: clave (4B), longitud (int) y título sin '\0' */
    fwrite(book->book_id, PK_SIZE, 1, fp);
    fwrite(&lenTitle, sizeof(int), 1, fp);
    fwrite(book->title, lenTitle, 1, fp);

    fclose(fp);

    return addIndexEntry(book->book_id, bookOffset, indexName);
}
