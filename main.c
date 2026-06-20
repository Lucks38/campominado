#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#define BOARDSIZELIMIT 100*100

typedef struct 
{
    uint8_t haveBomb;
    uint8_t isFlagged;
    uint8_t adjacentBombs;
    uint8_t isRevealed;
} Index;

void swap(size_t *firstValue, size_t *secondValue)
{
    size_t temp = *firstValue;
    *firstValue = *secondValue;
    *secondValue = temp;
}

Index* initBoard(size_t height, size_t width)
{
    size_t size = height * width;
    if (size > BOARDSIZELIMIT)
    {
        printf("ERROR: Board limit is %d", BOARDSIZELIMIT);
        return NULL;
    }
    
    Index *Board = calloc(size, sizeof(Index));

    if (Board == NULL)
    {
        printf("ERROR: Board address is NULL");
        return NULL;
    }
    
    return Board;
}

void placeBombs(size_t arraySize, Index* Board, size_t bombQuantity)
{
    if (bombQuantity >= arraySize)
    {
        printf("ERROR: Bomb quantity equal or greater than board size");
        return;
    }
    
    if (Board == NULL)
    {
        printf("ERROR: Board address is NULL");
        return;
    }
    size_t *indexes = calloc(arraySize, sizeof(size_t));
    
    for (size_t i = 0; i < arraySize; i++)
    {
        indexes[i] = i;
    }

    for (size_t i = arraySize - 1; i > 0; i--)
    {
        size_t j = (size_t)rand() % (i + 1);
        swap(&indexes[i], &indexes[j]);
    }

    for (size_t i = 0; i < bombQuantity; i++)
    {
        Board[indexes[i]].haveBomb = 1;
    }
    free(indexes);
}

void calcAdjacent(Index* Board, size_t height, size_t width)
{
    if (Board == NULL)
    {
        printf("ERROR: Board address is NULL");
        return;
    }

    int offsets[8][2] = {
    {-1, -1}, {-1, 0}, {-1, 1},
    { 0, -1},          { 0, 1},
    { 1, -1}, { 1, 0}, { 1, 1}
    };

    for (size_t i = 0; i < height*width; i++)
    {
        uint8_t count = 0;
        int line = (int)i / (int)width;
        int col  = (int)i % (int)width;
        for (size_t j = 0; j < 8; j++)
        {
        int newLine = line + offsets[j][0];
        int newCol = col + offsets[j][1];

        if (newLine >= 0 && newLine < (int)height && newCol >= 0 && newCol < (int)width)
        {
            if (Board[newLine * (int)width + newCol].haveBomb)
            {
                count++;
            }
            
        }
        }
        Board[i].adjacentBombs = count;
    }
}
