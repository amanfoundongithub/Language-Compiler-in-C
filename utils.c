#include "utils.h"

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