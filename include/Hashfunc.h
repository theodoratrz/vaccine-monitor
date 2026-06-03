#ifndef HASH_FUNC_H
#define HASH_FUNC_H

unsigned long djb2(const char *str);

unsigned long sdbm(const char *str);

unsigned long hash_i(const char *str, unsigned int i);

#endif