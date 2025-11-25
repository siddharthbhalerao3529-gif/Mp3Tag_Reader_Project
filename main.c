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
#include "main.h"
#include "id3_reader.h"
#include "id3_writer.h"

void display_help()
{
    printf("MP3 Tag Reader/Editor - Usage:\n");
    printf("  ./mp3tagreader view <filename>    - View ID3 tags\n");
    printf("  ./mp3tagreader edit <filename> <tag> <value> - Edit a specific tag\n");
    printf("  ./mp3tagreader help              - Display this help message\n");
    printf("\nAvailable tags for editing:\n");
    printf("  -t or --title    - Song title\n");
    printf("  -a or --artist   - Artist name\n");
    printf("  -A or --album    - Album name\n");
    printf("  -y or --year     - Release year\n");
    printf("  -c or --comment  - Comment\n");
    printf("  -g or --genre    - Genre\n");
}

char check_operation_type(char *argv[])
{
    if (argv[1] == NULL)
        return '\0';

    if (strcmp(argv[1], "-v") == 0)
        return 'v';
    else if (strcmp(argv[1], "-e") == 0)
        return 'e';
    else if (strcmp(argv[1], "-h") == 0)
        return 'h';
    else
        return '\0'; // Invalid option
}

char *tag(char *edit_get_tag)
{

    if (strcmp(edit_get_tag, "-t") == 0)
        return "TIT2"; // title
    else if (strcmp(edit_get_tag, "-a") == 0)
        return "TPE1"; // artist
    else if (strcmp(edit_get_tag, "-A") == 0)
        return "TALB"; // album
    else if (strcmp(edit_get_tag, "-y") == 0)
        return "TYER"; // year
    else if (strcmp(edit_get_tag, "-c") == 0)
        return "COMM"; // Comment
    else if (strcmp(edit_get_tag, "-g") == 0)
        return "TCON"; // genere
    else
        return NULL;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        display_help();
        return 1;
    }

    char op_type = check_operation_type(argv);

    switch (op_type)
    {
    case 'v':
        printf("you are choosing view tag for mp3 file\n");
        view_tags(argv[2]);
        break;
    case 'e':
        if (argc < 5)
        {
            printf("Not engough argument for efit operation \n");
            display_help();
            return 1;
        }
        char *tag_to_edit = tag(argv[2]);
        if (tag_to_edit == NULL)
        {
            printf("failed to get tag not in option \n");
            return 1;
        }
        char *value = argv[3];
        char *filename = argv[4];
        if (edit_tag(tag_to_edit, value, filename) == 0)
        {
            printf("failed to edit the given tag\n");
            return 1;
        }
        printf("the tag successfully edited \n");
        break;

    case 'h':
        display_help();
        break;
    default:
        printf("Error: Unknown operation '%s'\n", argv[2]);
        display_help();
        return 1;
    }

    return 0;
}
