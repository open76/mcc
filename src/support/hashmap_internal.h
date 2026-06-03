#ifndef MCC_SUPPORT_HASHMAP_INTERNAL_H
#define MCC_SUPPORT_HASHMAP_INTERNAL_H

#include <mcc/common.h>

#define INIT_SIZE 16
#define HIGH_WATERMARK 70
#define LOW_WATERMARK 50
#define TOMBSTONE ((void *)-1)

uint64_t mcc_hash_bytes(char *s, int len);
bool mcc_hash_entry_matches(HashEntry *ent, char *key, int keylen);
HashEntry *mcc_hashmap_get_entry(HashMap *map, char *key, int keylen);
HashEntry *mcc_hashmap_get_or_insert_entry(HashMap *map, char *key, int keylen);
void mcc_hashmap_rehash(HashMap *map);

#endif // MCC_SUPPORT_HASHMAP_INTERNAL_H
