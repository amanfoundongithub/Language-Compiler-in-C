#include "utils.h"
#include <string.h>

bool is_whitespace_character(char c) {
    if(c == ' ') {
        return true;
    }
    if(c == '\t') {
        return true;
    }
    if(c == '\r') {
        return true;
    }
    if(c == '\n') {
        return true;
    }
    return false;
}

bool is_end_of_line_or_str(char c) {
    if(c == END_OF_LINE || c == END_OF_STR) {
        return true;
    }
    return false;
}

void set_dst_as_trimmed_src(const char* src, char* dest, int length, int max_length) {
    int copy_length = length < max_length ? length : max_length;
    strncpy(dest, src, copy_length);
    dest[copy_length] = END_OF_STR;
}