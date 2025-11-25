#ifndef ID3_READER_H
#define ID3_READER_H

/**
 * @brief Validates if the file is an MP3 file
 * @param file The filename to validate
 * @return 1 if valid, 0 if invalid
 */
int readAndValidate_view(char *file);

/**
 * @brief Displays ID3 tags from an MP3 file
 * @param filename The MP3 file to read tags from
 */
void view_tags(char *filename);

#endif // ID3_READER_H