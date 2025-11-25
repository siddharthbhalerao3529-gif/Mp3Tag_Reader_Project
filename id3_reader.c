/*
name - siddharth bhalerao
date - 11-7-25
description - A command-line utility for reading and editing ID3 metadata tags in MP3 audio files.
              The tool allows users to view and modify common audio file attributes like title,
              artist, album, year, genre, and comments.

              core implementation -
                                     Big-endian to little-endian conversion for proper tag size reading

                                      Binary file I/O operations for MP3 file integrity

                                      Dynamic memory allocation for tag data handling
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void convert_big_to_lit(int *size)
{
    unsigned char *bytes = (unsigned char *)size;
    for (int i = 0; i < 2; i++)
    {
        unsigned char temp = bytes[i];
        bytes[i] = bytes[3 - i];
        bytes[3 - i] = temp;
    }
}
void view_tags(char *org_file)
{
    FILE *fptr = fopen(org_file, "r"); // Use passed filename
    if (fptr == NULL)
    {
        perror("Failed to open file");
        return;
    }

    fseek(fptr, 10, SEEK_SET); // Skip ID3 header

    printf("\nAll ID3 Tags Found:\n------------------\n");

    for (int i = 0; i < 20; i++) // Loop over tag frames
    {
        char tag[5] = {0};
        int size;

        // Read tag name (4 bytes) + size (4 bytes)
        if (fread(tag, 1, 4, fptr) != 4 || fread(&size, 1, 4, fptr) != 4)
            break;

        convert_big_to_lit(&size); // Convert from big-endian to little-endian
        fseek(fptr, 3, SEEK_CUR);  // Skip 3 bytes (flags + encoding)

        if (size <= 1)
        {
            fseek(fptr, size, SEEK_CUR); // Skip invalid or empty tag
            continue;
        }

        char *data = malloc(size);
        if (!data)
        {
            perror("Memory allocation failed");
            break;
        }

        fread(data, 1, size - 1, fptr); // Read metadata (size - 1 for encoding byte)
        data[size - 1] = '\0';          // Null-terminate

        // Match known tags
        if (strcmp(tag, "TIT2") == 0)
            printf("Title   : %s\n", data);
        else if (strcmp(tag, "TPE1") == 0)
            printf("Artist  : %s\n", data);
        else if (strcmp(tag, "TALB") == 0)
            printf("Album   : %s\n", data);
        else if (strcmp(tag, "TYER") == 0)
            printf("Year    : %s\n", data);
        else if (strcmp(tag, "TCON") == 0)
            printf("Genre   : %s\n", data);
        else if (strcmp(tag, "COMM") == 0)
            printf("Comment : %s\n", data);

        free(data);
    }

    fclose(fptr);
}
