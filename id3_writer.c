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
#include <string.h>
#include <stdlib.h>

#include "id3_writer.h"

int validate_file(char *filename)
{
    if (strstr(filename, ".mp3") == NULL)
    {
        printf("given file is not in mp3 formate\n");
        return 0;
    }
    return 1;
}

int convertBigToLittle(int *size)
{
    unsigned char *bytes = (unsigned char *)size;
    for (int i = 0; i < 2; i++)
    {
        unsigned char tempvar = bytes[i];
        bytes[i] = bytes[3 - i];
        bytes[3 - i] = tempvar;
    }
}
int edit_tag(char *tag, char *value, char *filename)
{
    printf("edit tag started \n");
    if (!validate_file(filename))
    {
        printf("given file is not in correct formate\n");
        return 0;
    }
    FILE *file_in = fopen(filename, "r");
    if (file_in == NULL)
    {
        printf("failed to open file \n");
        return 0;
    }

    FILE *file_out = fopen("temp.mp3", "w+");
    if (file_out == NULL)
    {
        printf("failed to open temp file \n");
        fclose(file_in);
        return 0;
    }

    char header[10] = {0};
    fread(header, 1, 10, file_in);

    fwrite(header, 1, 10, file_out);

    int tag_find = 0;

    do
    {
        char tag_name[5] = {0};
        int tag_size;
        char flag_tag[2];

        fread(tag_name, 1, 4, file_in);
        fread(&tag_size, 1, 4, file_in);
        convertBigToLittle(&tag_size);
        fread(flag_tag, 1, 2, file_in);

        if (tag_size <= 0 || tag_name[0] == 0)
        {
            fseek(file_in, -10, SEEK_CUR);
            break;
        }

        char *data_tag = malloc(tag_size);
        if (data_tag == NULL)
        {
            printf("failed to allocated size for tagadata\n");
            return 0;
        }

        fread(data_tag, 1, tag_size, file_in);

        if (strcmp(tag, tag_name) == 0) // when
        {
            tag_find = 1;
            int newsize = strlen(value) + 1;
            int bigsize = newsize;
            convertBigToLittle(&bigsize);

            fwrite(tag_name, 1, 4, file_out);

            fwrite(&bigsize, 1, 4, file_out);

            fwrite(flag_tag, 1, 2, file_out);
            fputc(0, file_out);

            fwrite(value, 1, strlen(value), file_out);
        }
        else
        {
            int tag_oldsize = tag_size;
            fwrite(tag_name, 1, 4, file_out);
            convertBigToLittle(&tag_size);
            fwrite(&tag_size, 1, 4, file_out);
            fwrite(flag_tag, 1, 2, file_out);
            fwrite(data_tag, 1, tag_oldsize, file_out);
        }
        free(data_tag);

    } while (1);

    // when no tag found then add
    if (!tag_find)
    {
        int size = strlen(value) + 1;
        int bigsize = size;
        fwrite(tag, 1, 4, file_out);

        convertBigToLittle(&bigsize);
        fwrite(&bigsize, 1, 4, file_out);

        char flag[2] = {0, 0};
        fwrite(flag, 1, 2, file_out);

        fputc(0, file_out);

        fwrite(value, 1, strlen(value), file_out);
    }

    // copy remaining data
    char buffer[1024];
    unsigned int bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), file_in)) > 0)
    {
        fwrite(buffer, 1, bytes, file_out);
    }

    fclose(file_in);
    fclose(file_out);
    remove(filename);
    rename("temp.mp3", filename);

    return 1;
}
