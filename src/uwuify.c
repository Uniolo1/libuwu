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

#include "h/uwuify.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>

#include "h/dictionary.h"
#include "h/parse.h"

const char *uwu_INFO = "libuwu v2.2.1 <https://github.com/uniolo1/libuwu>";
const uint16_t uwu_VERSION[3] = {2, 2, 1};
// 'uwu_number_of_default_replacements' defined in defaults.c
#define DEFAULT_STUTTER_CHANCE 6 // 1 in 6

uint8_t uwu_init(uwu_instance *instance)
{
	if (instance->internal == NULL)
		instance->internal = malloc(sizeof(*instance->internal));
	else if (instance->internal->initalized)
	{
		// close and then reinitalize
		uwu_close(instance);
		instance->internal = malloc(sizeof(*instance->internal));
	}

	if (instance->internal == NULL)
	{
		instance->errwu = "failed to allocate memory for instance";
		return 1;
	}

	instance->internal->rng_function = uwu_rng_next;
	instance->internal->replacement_dictionary =
	    uwu_dict_create(uwu_number_of_default_replacements + 1);

	if (instance->internal->replacement_dictionary == NULL)
	{
		instance->errwu = "failed to allocate memory for dictionary";
		return 1;
	}

	instance->stutter_chance = DEFAULT_STUTTER_CHANCE;
	instance->errwu = NULL;

	instance->internal->initalized = true;
	return 0;
}

// WARNING: any instance that is closed must be re-initalized!
void uwu_close(uwu_instance *instance)
{
	if (instance->internal == NULL)
		return;

	uwu_dict_free(instance->internal->replacement_dictionary);
	free(instance->internal);
	instance->internal = NULL;
}

/*
 * implementation of:
 * 	char *uwu_uwuify(uwu_instance *instance, char *input);
 * has been moved to parse.c
 */

void uwu_fperrwu(FILE *stream, uwu_instance *instance, char *message)
{
	// basically just perror but libuwu, ensures errwu is not NULL.
	fprintf(stream, "%s:", message);
	if (instance->errwu != NULL)
		fprintf(stream, " %s", instance->errwu);
	fprintf(stream, "\n");
}

void uwu_perrwu(uwu_instance *instance, char *message)
{
	uwu_fperrwu(stderr, instance, message);
}

// NOTICE: next breaking release should change this to be outside the 'internal' struct,
// and make this so that it is set outside of this function by the calling code.
void uwu_rng_change(uwu_instance *instance, uint64_t (*func)(uint64_t *))
{
	instance->internal->rng_function = func;
}

char *uwu_replacement_get_value(uwu_instance *instance, const char *key)
{
	return uwu_dict_get(instance->internal->replacement_dictionary, key);
}

uint8_t uwu_replacement_update(uwu_instance *instance, const char *key, const char *value)
{
	uint8_t ret = uwu_dict_set(instance->internal->replacement_dictionary, key, value);

	if (ret != 0)
		instance->errwu = "failed to allocate memory for new item";

	return ret;
}

uint8_t uwu_replacement_remove(uwu_instance *instance, const char *key)
{
	uwu_dict_remove(instance->internal->replacement_dictionary, key);
	return 0;
}

long uwu_replacement_get_items(uwu_instance *instance, char ***output)
{
	return uwu_dict_get_items(instance->internal->replacement_dictionary, output);
}

void uwu_free_result_of_replacement_get_items(char ***input)
{
	if (input == NULL || *input == NULL)
		return;

	for (size_t i = 0; (*input)[i] != NULL; i++)
		free((*input)[i]);

	free(*input);
	*input = NULL;
}

/*
 * implementation of:
 * 	uint8_t uwu_replacement_load_defaults(uwu_instance *instance);
 * has been moved to defaults.c
 */
