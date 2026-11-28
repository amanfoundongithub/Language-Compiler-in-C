#ifndef UTILS_H_
#define UTILS_H_

#include <stdbool.h>

#define END_OF_STR '\0'
#define END_OF_LINE '\n'
#define COMMENT_START '/'

/**
 * Utility to check if the character is whitespace or not.
 * 
 * @param c the character to check
 * 
 */
bool is_whitespace_character(char c);

/**
 * Utility to check if the character is a end of string/line
 * 
 * @param c the character to check
 */
bool is_end_of_line_or_str(char c);

/**
 * Utility to copy a source to a destionation, with controller
 * max length
 * 
 * @param src the source string
 * @param dest the destination string
 * @param max_length the maximum length to copy
 */
void set_dst_as_trimmed_src(const char* src, char* dest, int length, int max_length);

#endif