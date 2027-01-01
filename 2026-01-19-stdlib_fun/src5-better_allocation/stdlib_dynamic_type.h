#include <stdlib.h>

#define STDLIB_DYNAMIC_TYPE_INITIAL_CAPACITY 64
#define STDLIB_DYNAMIC_TYPE_INITIAL_CAPACITY_INCREMENT 64
#define STDLIB_DYNAMIC_TYPE_INITIAL_CAPACITY_INCREMENT_FACTOR 2
#define STDLIB_DYNAMIC_TYPE_INITIAL_MAX_CAPACITY_INCREMENT 1024

#define STDLIB_DYNAMIC_TYPE_OK 0
#define STDLIB_DYNAMIC_TYPE_ERROR_ALLOC_FAIL 1

typedef struct stdlib_dynamic_type_base
{
	size_t sizeof_data;
	int (*func_cmp)(const void *, const void *) ;
	int (*func_search)(const void *, const void *) ;
} stdlib_dynamic_type_base ;

typedef struct stdlib_dynamic_type_storage
{
	size_t capacity;
	size_t capacity_increment;
	size_t max_capacity_increment;
	size_t capacity_increment_factor;
	size_t nmemb;
	void* data ;
} stdlib_dynamic_type_storage ;

typedef struct stdlib_dynamic_type_instance
{
	stdlib_dynamic_type_base instance_type ;
	stdlib_dynamic_type_storage storage ;
} stdlib_dynamic_type_instance ;

int stdlib_dynamic_type_init(
	struct stdlib_dynamic_type_instance *dyn
)
{
	dyn->storage.capacity = STDLIB_DYNAMIC_TYPE_INITIAL_CAPACITY;
	dyn->storage.capacity_increment = STDLIB_DYNAMIC_TYPE_INITIAL_CAPACITY_INCREMENT;
	dyn->storage.max_capacity_increment = STDLIB_DYNAMIC_TYPE_INITIAL_MAX_CAPACITY_INCREMENT;
	dyn->storage.capacity_increment_factor = STDLIB_DYNAMIC_TYPE_INITIAL_CAPACITY_INCREMENT_FACTOR;

	dyn->storage.nmemb = 0;
	dyn->storage.data = (char *)malloc(
		dyn->storage.capacity
		* dyn->instance_type.sizeof_data
	);

	if (dyn->storage.data == NULL)
	{
		return STDLIB_DYNAMIC_TYPE_ERROR_ALLOC_FAIL;
	}

	return STDLIB_DYNAMIC_TYPE_OK;
}

void stdlib_dynamic_type_free(
	struct stdlib_dynamic_type_instance *dyn
)
{
	free(dyn->storage.data);
}

void * stdlib_dynamic_type_auto_increase_capacity(
	stdlib_dynamic_type_instance *dyn
)
{
	size_t next_incr = dyn->storage.capacity_increment * dyn->storage.capacity_increment_factor;

	if (next_incr > dyn->storage.max_capacity_increment)
	{
		next_incr = dyn->storage.max_capacity_increment;
	}

	dyn->storage.capacity_increment = next_incr;

	dyn->storage.capacity = dyn->storage.capacity_increment + dyn->storage.capacity;

	void * ptr = realloc(
		dyn->storage.data,
		dyn->storage.capacity * dyn->instance_type.sizeof_data
	);

	return ptr;
}

int stdlib_dynamic_type_add_entry(
	stdlib_dynamic_type_instance *dyn,
	void* entry
)
{
	if (dyn->storage.capacity == dyn->storage.nmemb)
	{
		void * ptr = stdlib_dynamic_type_auto_increase_capacity(dyn);

		if (ptr == NULL )
		{
			return STDLIB_DYNAMIC_TYPE_ERROR_ALLOC_FAIL;
		}
		
		dyn->storage.data = ptr;
	}
	
	* (char *)( dyn->storage.data + (
		dyn->storage.nmemb++ * dyn->instance_type.sizeof_data
	) ) = * (char *)entry ;
	
	return STDLIB_DYNAMIC_TYPE_OK;
}

void stdlib_dynamic_type_instance_qsort(
	stdlib_dynamic_type_instance * dyn
)
{
	qsort(
		dyn->storage.data,
		dyn->storage.nmemb,
		dyn->instance_type.sizeof_data,
		dyn->instance_type.func_cmp
	);
}

void * stdlib_dynamic_type_instance_bsearch(
	void * key,
	stdlib_dynamic_type_instance * dyn 
)
{
	return bsearch(
		key,
		dyn->storage.data,
		dyn->storage.nmemb,
		dyn->instance_type.sizeof_data,
		dyn->instance_type.func_search
	);
}

