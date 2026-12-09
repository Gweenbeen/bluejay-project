// main.c - Canonical program entry point

#define NOASSERT

#include "driver/compiler.h"
#include "hash_map.h"

/*

int main(int argc, const char *argv[])
{
	compiler_run(argc, argv);

	return 0;
}
*/

int main(int argc, const char* argv[])
{
	struct HashMap phone_book = {0};

	if (!hash_map_init(&phone_book, 4)) {
		fprintf(stderr, "Hash map failed to initialize\n");
		return -1;
	}

	hash_map_insert(&phone_book, "Abagail", "617-229-2359");
	hash_map_insert(&phone_book, "Bobby", "617-359-3945");
	hash_map_insert(&phone_book, "Claire", "617-359-3945");
	hash_map_insert(&phone_book, "Daniel", "617-359-3945");
	hash_map_insert(&phone_book, "Elizabeth", "617-359-3945");
	hash_map_insert(&phone_book, "Frank", "617-359-3945");
	hash_map_insert(&phone_book, "Gabriel", "617-359-3945");
	hash_map_insert(&phone_book, "Howard", "617-359-3945");
	hash_map_insert(&phone_book, "Issac", "617-359-3945");
	hash_map_insert(&phone_book, "James", "617-359-3945");
	hash_map_insert(&phone_book, "Keith", "617-359-3945");
	hash_map_insert(&phone_book, "Louis", "617-359-3945");
	hash_map_insert(&phone_book, "Mabel", "617-359-3945");
	hash_map_insert(&phone_book, "Nathan", "617-359-3945");
	hash_map_insert(&phone_book, "Offred", "617-359-3945");
	hash_map_insert(&phone_book, "Pascal", "617-359-3945");
	hash_map_insert(&phone_book, "Quinn", "617-359-3945");
	hash_map_insert(&phone_book, "Rachel", "617-359-3945");
	hash_map_insert(&phone_book, "Spiderman", "617-359-3945");
	hash_map_insert(&phone_book, "Thomas", "617-359-3945");
	hash_map_insert(&phone_book, "Urel", "617-359-3945");
	hash_map_insert(&phone_book, "Victor", "617-359-3945");
	hash_map_insert(&phone_book, "William", "617-359-3945");
	hash_map_insert(&phone_book, "Xavier", "617-359-3945");
	hash_map_insert(&phone_book, "Yung", "617-359-3945");
	hash_map_insert(&phone_book, "Zachary", "617-359-3945");

	struct HashMapEntry* entry = hash_map_at(&phone_book, 500);

	printf("%s\n", entry->key);

	hash_map_free(&phone_book);

	printf("woop woop\n");
	return 0;
}
