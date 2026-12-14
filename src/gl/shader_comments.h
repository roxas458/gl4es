#ifndef GL4ES_SHADER_COMMENTS_H
#define GL4ES_SHADER_COMMENTS_H

/* Remove comments in place, keeping token boundaries and physical newlines.
 * The write cursor never advances beyond the read cursor. */
static inline void gl4es_strip_shader_comments(char *code)
{
    char *read = code, *write = code;
    while (*read) {
        if (read[0] == '/' && read[1] == '*') {
            *write++ = ' ';
            read += 2;
            while (*read && !(read[0] == '*' && read[1] == '/')) {
                if (*read == '\r' || *read == '\n')
                    *write++ = *read;
                ++read;
            }
            if (*read)
                read += 2;
        } else if (read[0] == '/' && read[1] == '/') {
            *write++ = ' ';
            read += 2;
            while (*read) {
                if (*read == '\\' && (read[1] == '\r' || read[1] == '\n')) {
                    char first = *++read;
                    *write++ = *read++;
                    if ((first == '\r' && *read == '\n') ||
                        (first == '\n' && *read == '\r'))
                        *write++ = *read++;
                } else if (*read == '\r' || *read == '\n') {
                    break;
                } else {
                    ++read;
                }
            }
        } else if (*read == '"' || *read == '\'') {
            char quote = *read;
            *write++ = *read++;
            while (*read && *read != '\r' && *read != '\n') {
                char c = *read++;
                *write++ = c;
                if (c == quote)
                    break;
                if (c == '\\' && *read && *read != '\r' && *read != '\n')
                    *write++ = *read++;
            }
        } else {
            *write++ = *read++;
        }
    }
    *write = '\0';
}

#endif
