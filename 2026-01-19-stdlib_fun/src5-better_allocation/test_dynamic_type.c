#include <stdio.h>
#include "stdlib_dynamic_type.h"
#include "stdlib_dynamic_type_base_macros.h"

// stdlib_dynamic_cmp_type(int)
stdlib_dynamic_type_defs(int)

int main(int argc, char * argv[])
{
	printf("Hello, world.\n");

	// stdlib_dynamic_instance some_int_storage = {
	//	.instance_type = stdlib_dynamic_type__int
	// };

	stdlib_dynamic_type_instance some_int_storage = stdlib_dynamic_type_instance_get(int);
	int result = stdlib_dynamic_type_init(&some_int_storage);

	int * i1 = (int *)malloc(sizeof(int));
	*i1 = 5;

	int * i2 = (int *)malloc(sizeof(int));
	*i2 = 4;

	int * i3 = (int *)malloc(sizeof(int));
	*i3 = 7;

	stdlib_dynamic_type_add_entry(
		&some_int_storage,
		i1
	);

	stdlib_dynamic_type_add_entry(
		&some_int_storage,
		i2
	);

	stdlib_dynamic_type_add_entry(
		&some_int_storage,
		i3
	);

	stdlib_dynamic_type_instance_qsort(&some_int_storage);

	printf("Our storage:\n");
	int counter;
	for (counter = 0 ; counter < some_int_storage.storage.nmemb; counter ++)
	{
		printf("Counter: %d\tValue: %d\n",
			counter,
			stdlib_dynamic_type_instance_dereference(int)
			stdlib_dynamic_type_instance_get_index(some_int_storage, counter)
//			* ( int * )
//( some_int_storage.storage.data + counter * some_int_storage.instance_type.sizeof_data )
//			* (int *)(
//				some_int_storage.storage.data
//				+ counter * some_int_storage.instance_type.sizeof_data
//			)
		);
	}

	printf("\nOur original values:\n");
	printf("i1: %d\n", *i1);
	printf("i2: %d\n", *i2);
	printf("i3: %d\n", *i3);
	
	stdlib_dynamic_type_free(&some_int_storage);
	free(i1);
	free(i2);
	free(i3);	
	return 0;
}
