// SPDX-FileCopyrightText: NONE
// SPDX-License-Identifier: Unlicense

/*
 * This is free and unencumbered software released into the public domain.
 *
 * Anyone is free to copy, modify, publish, use, compile, sell, or distribute this software,
 * either in source code form or as a compiled binary, for any purpose, commercial or
 * non-commercial, and by any means.

 * In jurisdictions that recognize copyright laws, the author or authors of this software
 * dedicate any and all copyright interest in the software to the public domain. We make this
 * dedication for the benefit of the public at large and to the detriment of our heirs and
 * successors. We intend this dedication to be an overt act of relinquishment in perpetuity of
 * all present and future rights to this software under copyright law.

 * THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
 * PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES
 * OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT
 * OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */

// HERE BE DRAGONS:
// AI (Google search summary / Gemini) GENERATED CODE USED HEAVILY HERE!

#include "h/dictionary.h"

#include "h/case.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *uwu_strdup(const char *input)
{
	char *ret = malloc(strlen(input) + 1);
	if (ret == NULL)
		return NULL;

	strcpy(ret, input);
	return ret;
}

static unsigned long djb2_hash(const char *str)
{
	unsigned long hash = 5381;
	int c;
	while ((c = *str++))
	{
		c = tolower(c);
		hash = ((hash << 5) + hash) + c; // hash * 33 + c
	}
	return hash;
}

// Initialize the dictionary
struct uwu_internal_Dictionary *uwu_dict_create(size_t initial_capacity)
{
	struct uwu_internal_Dictionary *dict = malloc(sizeof(struct uwu_internal_Dictionary));
	if (!dict)
		return NULL;

	dict->capacity = initial_capacity > 0 ? initial_capacity : 16;
	dict->size = 0;
	dict->buckets = calloc(dict->capacity, sizeof(struct uwu_internal_Node *));

	if (!dict->buckets)
	{
		free(dict);
		return NULL;
	}
	return dict;
}

static int uwu_dict_resize(struct uwu_internal_Dictionary *dict, size_t new_capacity)
{
	struct uwu_internal_Node **old_buckets = dict->buckets;
	size_t old_capacity = dict->capacity;

	dict->buckets = calloc(new_capacity, sizeof(struct uwu_internal_Node *));
	if (!dict->buckets)
	{
		dict->buckets = old_buckets; // Revert on failure
		return 1;
	}

	dict->capacity = new_capacity;
	dict->size = 0; // Will be re-counted as we re-insert

	for (size_t i = 0; i < old_capacity; i++)
	{
		struct uwu_internal_Node *curr = old_buckets[i];
		while (curr)
		{
			uwu_dict_set(dict, curr->key, curr->value);
			struct uwu_internal_Node *temp = curr;
			curr = curr->next;
			free(temp->key);
			free(temp->value);
			free(temp);
		}
	}
	free(old_buckets);
	return 0;
}

// Insert or update a key-value pair
int uwu_dict_set(struct uwu_internal_Dictionary *dict, const char *key, const char *value)
{
	// Resize if load factor exceeds 0.75
	if ((float)dict->size / dict->capacity > 0.75)
	{
		if (uwu_dict_resize(dict, dict->capacity * 2))
			return 1;
	}

	unsigned long slot = djb2_hash(key) % dict->capacity;
	struct uwu_internal_Node *curr = dict->buckets[slot];

	// Check if key already exists, update value if so
	while (curr)
	{
		if (strcmp(curr->key, key) == 0)
		{
			free(curr->value);
			curr->value = uwu_strdup(value);
			uwu_make_lowercase(&curr->value);
			return 0;
		}
		curr = curr->next;
	}

	// Otherwise, create a new node
	struct uwu_internal_Node *new_node = malloc(sizeof(struct uwu_internal_Node));
	if (!new_node)
		return 1;

	new_node->key = uwu_strdup(key);
	new_node->value = uwu_strdup(value);
	uwu_make_lowercase(&new_node->key);
	uwu_make_lowercase(&new_node->value);

	new_node->next = dict->buckets[slot];
	dict->buckets[slot] = new_node;
	dict->size++;
	return 0;
}

int uwu_dict_remove(struct uwu_internal_Dictionary *dict, const char *key)
{
	unsigned long slot = djb2_hash(key) % dict->capacity;
	struct uwu_internal_Node *curr = dict->buckets[slot];
	struct uwu_internal_Node *prev = NULL;

	while (curr)
	{
		if (uwu_is_same_string_nocase(curr->key, key))
		{
			// Remove from linked list
			if (prev)
				prev->next = curr->next;
			else
				dict->buckets[slot] = curr->next;

			// Free the node's resources
			free(curr->key);
			free(curr->value);
			free(curr);

			dict->size--;
			return 0;
		}

		prev = curr;
		curr = curr->next;
	}

	// Key wasn't found
	return 1;
}

// Retrieve a value by key (returns NULL if not found)
char *uwu_dict_get(struct uwu_internal_Dictionary *dict, const char *key)
{
	unsigned long slot = djb2_hash(key) % dict->capacity;
	struct uwu_internal_Node *curr = dict->buckets[slot];

	while (curr)
	{
		if (uwu_is_same_string_nocase(curr->key, key))
		{
			uwu_make_lowercase(&curr->value);
			return curr->value;
		}
		curr = curr->next;
	}
	return NULL;
}

// Free all memory associated with the dictionary
void uwu_dict_free(struct uwu_internal_Dictionary *dict)
{
	if (!dict)
		return;
	for (size_t i = 0; i < dict->capacity; i++)
	{
		struct uwu_internal_Node *curr = dict->buckets[i];
		while (curr)
		{
			struct uwu_internal_Node *temp = curr;
			curr = curr->next;
			free(temp->key);
			free(temp->value);
			free(temp);
		}
	}
	free(dict->buckets);
	free(dict);
}

long uwu_dict_get_items(struct uwu_internal_Dictionary *dict, char ***output)
{
	char **items = malloc((dict->size + 1) * sizeof(char *));
	if (!items)
		return -1;

	size_t index = 0;

	for (size_t i = 0; i < dict->capacity; i++)
	{
		struct uwu_internal_Node *curr = dict->buckets[i];

		while (curr)
		{
			items[index] = uwu_strdup(curr->key);

			if (!items[index])
			{
				// Clean up anything already allocated
				for (size_t j = 0; j < index; j++)
					free(items[j]);

				free(items);
				*output = NULL;
				return -1;
			}

			index++;
			curr = curr->next;
		}
	}

	items[index] = NULL;
	*output = items;

	return (long)index;
}
