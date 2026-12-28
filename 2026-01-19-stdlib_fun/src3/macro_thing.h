
// todo: write a payload version
// typdef struct std_dynamic_type_data__##DYNAMIC_TYPE \
// { \
// 	void * order ; \
// 	void * payload ; \
// } stdlib_dynamic_type_data__##DYNAMIC_TYPE ; \


#define stdlib_dynamic_cmp_name(DYNAMIC_TYPE) cmp_dynamic_type_##DYNAMIC_TYPE
#define stdlib_dynamic_type_defs(DYNAMIC_TYPE) \
\
DYNAMIC_TYPE stdlib_dynamic_type_cmp__##DYNAMIC_TYPE( const void * a , const void * b)\
{\
	DYNAMIC_TYPE ia = *(const DYNAMIC_TYPE *) a; \
	DYNAMIC_TYPE ib = *(const DYNAMIC_TYPE *) b; \
\
	if (ia < ib)\
	{\
		return -1;\
	}\
	else if (ia > ib)\
	{\
		return 1;\
	}\
	return 0;\
} \
stdlib_dynamic_type stdlib_dynamic_type__##DYNAMIC_TYPE = { \
.sizeof_data = sizeof(DYNAMIC_TYPE),\
.func_cmp = stdlib_dynamic_type_cmp__##DYNAMIC_TYPE,\
.func_search = stdlib_dynamic_type_cmp__##DYNAMIC_TYPE \
};

#define stdlib_dynamic_instance_get(DYNAMIC_TYPE) \
{ \
	.instance_type = stdlib_dynamic_type__##DYNAMIC_TYPE \
};

#define stdlib_dynamic_instance_get_index(NAME, INDEX) \
( \
	NAME.storage.data \
	+ INDEX * NAME.instance_type.sizeof_data \
)

#define stdlib_dynamic_instance_dereference(DYNAMIC_TYPE) \
* ( DYNAMIC_TYPE * ) 
