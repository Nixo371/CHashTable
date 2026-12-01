#include "hashtable.h"

#include <stdlib.h>
#include <string.h>

// TODO should I make this a "private" function and require a size?
// The value should be allocated previously, the key will be copied for ease of use with raw strings (hashtable_insert_int(hashtable, "example", 20))
//
// Return values
// 0 -> insert success
// 1 -> insert success, value overwritten
// -1 -> error
int hashtable_insert(HashTable* hashtable, char* key, void* value) {
	// printf("Inserting into hashtable with key '%s'\n", key);
	size_t hash = hashtable_hash(key) % hashtable->size;
	int replace = 0; // 1 means it's replacing an existing value
	// printf("Hash: %lu\n", hash);

	// Handle conflicts with linear (keep going down the list until find the key or an open spot)
	while (hashtable->keys[hash] != NULL) {
		if (strcmp(hashtable->keys[hash], key) == 0) {
			// TODO what happens if you try to insert and the key is already in the table?
			// Assume that the user knows what they're doing and just overwrite it
			// return (-1); // Maybe I need to have error codes in an ENUM?
			replace = 1;
			break; // found the one
		}
		hash = (hash + 1) % hashtable->size;
	}
	size_t key_len = strlen(key);

	// If replacing existing value with a new value, free old space to avoid memory leaks
	if (replace == 1) {
		free(hashtable->keys[hash]);
	}
	hashtable->keys[hash] = (char*) calloc(key_len + 1, sizeof(char));
	// hashtable->values[hash] = malloc(1 * sizeof(void *));

	strncpy(hashtable->keys[hash], key, key_len + 1);
	// TODO since helper functions allocate memory for the value, these values are leaked when overwritten
	// TODO find a good way to handle this
	hashtable->values[hash] = value;

	// Only increment the load if we're not overwriting an existing value
	if (replace == 0) {
		hashtable->load++;
	}
	double load_factor = (double)hashtable->load / hashtable->size;
	if (load_factor > hashtable->max_load_factor) {
		hashtable_resize(hashtable, hashtable->size * 2);
	}

	return (replace);
}

int hashtable_insert_int(HashTable* hashtable, char* key, int value) {
	void* value_ptr = (void *) malloc(1 * sizeof(int));
	*((int *)value_ptr) = value; // absolutely fucking disgusting

	return (hashtable_insert(hashtable, key, value_ptr));
}

int hashtable_insert_uint(HashTable* hashtable, char* key, unsigned int value) {
	void* value_ptr = (void *) malloc(1 * sizeof(unsigned int));
	*((unsigned int *)value_ptr) = value; // absolutely fucking disgusting

	return (hashtable_insert(hashtable, key, value_ptr));
}

int hashtable_insert_long(HashTable* hashtable, char* key, long int value) {
	void* value_ptr = (void *) malloc(1 * sizeof(long int));
	*((long int *)value_ptr) = value; // absolutely fucking disgusting

	return (hashtable_insert(hashtable, key, value_ptr));
}

int hashtable_insert_ulong(HashTable* hashtable, char* key, long unsigned int value) {
	void* value_ptr = (void *) malloc(1 * sizeof(long unsigned int));
	*((long unsigned int *)value_ptr) = value; // absolutely fucking disgusting

	return (hashtable_insert(hashtable, key, value_ptr));
}

int hashtable_insert_float(HashTable* hashtable, char* key, float value) {
	void* value_ptr = (void *) malloc(1 * sizeof(float));
	*((float *)value_ptr) = value; // absolutely fucking disgusting

	return (hashtable_insert(hashtable, key, value_ptr));
}

int hashtable_insert_double(HashTable* hashtable, char* key, double value) {
	void* value_ptr = (void *) malloc(1 * sizeof(double));
	*((double *)value_ptr) = value; // absolutely fucking disgusting

	return (hashtable_insert(hashtable, key, value_ptr));
}

int hashtable_insert_char(HashTable* hashtable, char* key, char value) {
	void* value_ptr = (void *) malloc(1 * sizeof(char));
	*((char *)value_ptr) = value; // absolutely fucking disgusting

	return (hashtable_insert(hashtable, key, value_ptr));
}

int hashtable_insert_str(HashTable* hashtable, char* key, char* value) {
	int value_len = strlen(value);
	void* value_ptr = (void *) malloc((value_len + 1) * sizeof(char));
	strncpy(value_ptr, value, value_len + 1); // should null-terminate the string
	
	return (hashtable_insert(hashtable, key, value_ptr));
}

