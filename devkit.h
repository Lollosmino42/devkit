#ifndef _DEVKIT_H // _DEVKIT_H
#define _DEVKIT_H
// #define DEVKIT_DEV // For development purposes


/* 
 * ##########
 * # DEVKIT #
 * ##########
 *
 * Current version -> Snapshot 9, patch 3
 * Devkit optional flags:
 *
 * DEVKIT_DEBUG to enable additional safety checks (assertions) in functions
 * DEVKIT_COMPAT to enable 
 * DEVKIT_STRIP_PREFIXES to strip 'dkt' prefix from functions and structs
 * DEVKIT_MATH to include math declarations and functions
 * DEVKIT_NO_FOREACH to disable 'enhanced for' implementation
 * DEVKIT_INTERFACING to disable features that wouldn't work when binding 
 *		this header to another language 
 * DEVKIT_ENABLE_EXTRA_ITERABLES (Read below for info)
 *
 * -----------------------------------------------------------------
 *
 * Devkit implementation flags:
 *
 * DEVKIT_HEAP_IMPLEMENTATION
 * DEVKIT_VIEW_IMPLEMENTATION
 * DEVKIT_ARRAY_IMPLEMENTATION
 * DEVKIT_STACK_IMPLEMENTATION
 * DEVKIT_LIST_IMPLEMENTATION
 * DEVKIT_STRING_IMPLEMENTATION
 * DEVKIT_SET_IMPLEMENTATION
 * DEVKIT_MAP_IMPLEMENTATION
 * DEVKIT_POINTERS_IMPLEMENTATION
 * DEVKIT_IMPLEMENTATION (defines all implementations above)
 *
 * DEVKIT_MATH_IMPLEMENTATION (defines DEVKIT_MATH automatically)
 *
 */

#ifdef DEVKIT_ENABLE_EXTRA_ITERABLES

/*
 * ###################
 * # EXTRA ITERABLES #
 * ###################
 *
 *
 * Unlike typical iterables in "higher" level lanuages,
 * this iterable can be reused! (Every iteration the counter is set to 0)
 *
 * --------------------------------------------------------------
 *
 * To make a structure iterable, make a function as such:
 *
 * DktIterator <func_name>( <struct_t> *<struct>)
 *
 * Then add below:
 * <struct_t> : <func_name>,
 * <struct_t2> : <func_name2>,
 *	.
 *	.
 * <struct_tN> : <func_nameN>
 *
 * Use commas for multiple entries. Last entry must not have a comma
 *
 */

// vvvv ADD YOUR ITERABLES HERE vvvv
#define _DEVKIT_EXTRA_ITERABLES			\



/*
 * Anything below here should not be touched
 */

#endif

#undef _DEVKIT_UNSUPPORTED
#if (defined(__cplusplus) && __cplusplus < 201100L) \
	|| (!defined(__cplusplus) && defined(__STDC_VERSION__) && __STDC_VERSION__ < 199900L)
#define _DEVKIT_UNSUPPORTED
#endif

#undef _DEVKIT_NEEDS_COMPAT
#if !defined(__cplusplus) && defined(__STDC__) && __STDC_VERSION__ < 202311
#define _DEVKIT_NEEDS_COMPAT
#endif

#ifdef _DEVKIT_UNSUPPORTED

#if defined(__cplusplus) && __cplusplus < 201100L
#error "Devkit does not support C++ standars older than C++11"
#else
#endif

#else

// _DEVKIT_NEEDS_COMPAT
#if defined(_DEVKIT_NEEDS_COMPAT) && !defined(DEVKIT_COMPAT)
#error "Devkit default C standard is C23. If you want to use it for older standars, enable DEVKIT_COMPAT"
#else

#ifdef DEVKIT_COMPAT
#define _DEVKIT_COMPAT
#endif

#ifdef DEVKIT_DEV // For development purposes
#define DEVKIT_IMPLEMENTATION
//#define DEVKIT_NO_FOREACH
#define DEVKIT_STRIP_PREFIXES
#define DEVKIT_DEBUG
#define DEVKIT_MATH_IMPLEMENTATION
//#define DEVKIT_INTERFACING


#define _DEVKIT_COMMA ,
#else
#define _DEVKIT_EXTRA_ITERABLES
#define _DEVKIT_COMMA
#endif

#define _DEVKIT_ITERABLES					\
	_DEVKIT_EXTRA_ITERABLES	_DEVKIT_COMMA


#ifdef _DEVKIT_COMPAT
#define nullptr NULL
#include <stdbool.h>
#endif

#ifndef __cplusplus
#define __restrict restrict
#endif


#ifdef DEVKIT_DEBUG
#define DKT_DEBUG(...) {__VA_ARGS__;}
#define DKT_ASSERT(expr, ...) if (!(expr)) { printf(__VA_ARGS__); exit(1); }
#else
#define DKT_DEBUG(...) 
#define DKT_ASSERT(expr, ...) 
#endif


/*
 * ##########
 * # ERRORS #
 * ##########
 */

#define DKT_ERROR_START "\x1B[0;37m[\x1B[1;31mDevkit Error\x1B[0;37m] "
#define DKT_ERROR_END   "\x1B[0m\n"
#define DKT_ERROR(fmt, ...) DKT_ERROR_START fmt " (Line %d, File %s)" DKT_ERROR_END
#define DKT_ERROR_LOCATION __LINE__, __FILE__

#define DKT_ERROR_NULLPTR \
	DKT_ERROR("Null pointer access"), DKT_ERROR_LOCATION

#define DKT_ERROR_SPAN_INVALID(start, end, length) \
	DKT_ERROR("Invalid span <start = %u, end = %u> for length <%u>"), \
	(start), (end), (length), DKT_ERROR_LOCATION

#define DKT_ERROR_OUT_OF_BOUNDS(idx, bound) \
	DKT_ERROR("Index <%u> out of bound <%u>"), \
	(idx), (bound), DKT_ERROR_LOCATION

#define DKT_ERROR_COLLECTION_EMPTY \
	DKT_ERROR("Collection can not be empty"), \
	DKT_ERROR_LOCATION

#define DKT_ERROR_COLLECTION_DIFF_TYPES(s1, s2) \
	DKT_ERROR("Collections can not have different type sizes <%u> and <%u>"), \
	(s1), (s2), DKT_ERROR_LOCATION

#define DKT_ERROR_COLLECTION_INVALID_TYPE(typesize) \
	DKT_ERROR("Collection can not accept type of size <%u>"), \
	(typesize), DKT_ERROR_LOCATION

#define DKT_ERROR_RANGE_INVALID(start, end) \
	DKT_ERROR("Invalid range span <start = %ld, end = %ld>"), \
	(start), (end), DKT_ERROR_LOCATION

#define DKT_ERROR_LINSPACE_INVALID(start, end) \
	DKT_ERROR("Invalid range span <start = %f, end = %f>"), \
	(start), (end), DKT_ERROR_LOCATION

#define DKT_ERROR_LINSPACE_STEPS(steps) \
	DKT_ERROR("Can not create a uniform range of <steps = %ld>"), \
	(steps), DKT_ERROR_LOCATION

#define DKT_ERROR_PTR_OVERLAP(a, b) \
	DKT_ERROR("Memory of pointers <%s = %p> and <%s = %p> must not overlap"), \
	(#a), (a), (#b), (b), DKT_ERROR_LOCATION

#define DKT_ERROR_VIEW_INV_LENGTH(length) \
	DKT_ERROR("Length of view <%u> is invalid because view is empty"), \
	(length), DKT_ERROR_LOCATION

#define DKT_ERROR_ARR_INITIALIZED \
	DKT_ERROR("Can not initialize an array that is already initialized"), \
	DKT_ERROR_LOCATION

#define DKT_ERROR_STACK_INITIALIZED \
	DKT_ERROR("Can not initialize a stack that is already initialized"), \
	DKT_ERROR_LOCATION

#define DKT_ERROR_STACK_INV_CAPACITY_NULLPTR(cap) \
	DKT_ERROR("Stack capacity <%u> is invalid because stack is empty"), \
	(cap), DKT_ERROR_LOCATION

#define DKT_ERROR_STACK_INV_CAPACITY_LENGTH(cap, length) \
	DKT_ERROR("Stack capacity is invalid : length %u > capacity %u"), \
	(cap), (length), DKT_ERROR_LOCATION

#define DKT_ERROR_LIST_INITIALIZED \
	DKT_ERROR("Can not initialize a list that is already initialized"), \
	DKT_ERROR_LOCATION

#define DKT_ERROR_STR_INV_CAPACITY_LENGTH(cap, length) \
	DKT_ERROR("String capacity is invalid: length %u > capacity %u"), \
	(cap), (length), DKT_ERROR_LOCATION

#define DKT_ERROR_STR_INV_CAPACITY_NULLPTR(cap) \
	DKT_ERROR("String capacity <%u> is invalid because string has no allocation"), \
	(cap), DKT_ERROR_LOCATION

#define DKT_ERROR_HEAP_INV_COMPARATOR_NULLPTR \
	DKT_ERROR("Heap comparator must not be null"), DKT_ERROR_LOCATION

#define DKT_ERROR_HEAP_INITIALIZED \
	DKT_ERROR("Can not initialize a heap that is already initialized"), DKT_ERROR_LOCATION

#define DKT_ERROR_SET_INITIALIZED \
	DKT_ERROR("Cannot initalize a set that has already been initialized"), \
	DKT_ERROR_LOCATION

#define DKT_ERROR_SET_INV_LENGTH_WHILE_EMPTY \
	DKT_ERROR("Set has invalid length > 0 while it's empty"), DKT_ERROR_LOCATION

#define DKT_ERROR_SET_INV_HASH_NULLPTR \
	DKT_ERROR("Set has invalid null hash function"), DKT_ERROR_LOCATION

#define DKT_ERROR_MAP_INITIALIZED \
	DKT_ERROR("Cannot initalize a map that has already been initialized"), \
	DKT_ERROR_LOCATION

#define DKT_ERROR_MAP_INV_KV_PAIR_SIZE(key_t, value_t, pair_t) \
	DKT_ERROR("Invalid key and value sizes (%u and %u) considering pair size %u"), \
	(key_t), (value_t), (pair_t), DKT_ERROR_LOCATION

#define DKT_ERROR_VEC_INV_NULLPTR \
	DKT_ERROR("Vector must not have null pointer to memory"), DKT_ERROR_LOCATION

#define DKT_ERROR_VEC_DIFF_LENGTH(dim1, dim2) \
	DKT_ERROR("Vectors <dim1 = %u, dim2 = %u> are not compatible"), \
	(dim1), (dim2), DKT_ERROR_LOCATION

#define DKT_ERROR_VEC_DIM_INVALID(dim) \
	DKT_ERROR("Invalid size <dim = %u> for vector"), \
	(dim), DKT_ERROR_LOCATION

#define DKT_ERROR_MAT_DIFF_SIZE(r1, c1, r2, c2) \
	DKT_ERROR("Matrices <%u x %u, %u x %u> are not compatible"), \
	(r1), (c1), (r2), (c2), DKT_ERROR_LOCATION

#define DKT_ERROR_MAT_DIM_INVALID(dim) \
	DKT_ERROR("Invalid size <dim = %u> for matrix"), \
	(dim), DKT_ERROR_LOCATION

#define DKT_ERROR_MAT_INV_NULLPTR \
	DKT_ERROR("Matrix must not have null pointer to memory"), DKT_ERROR_LOCATION

#define DKT_ERROR_MAT_INV_RCL_MISMATCH(rows, cols, length) \
	DKT_ERROR("Matrix rows and columns do not match matrix size: %u × %u != %u"), \
	(rows), (cols), (length), DKT_ERROR_LOCATION



#ifdef __cplusplus
#include <cstdio>
#include <cstring>
#include <cstdlib>
#else
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#endif

#include <alloca.h>


#ifdef DEVKIT_INTERFACING
#define DEVKIT_NO_FOREACH
#endif

#ifdef DEVKIT_IMPLEMENTATION

#define DEVKIT_MAP_IMPLEMENTATION
#define DEVKIT_SET_IMPLEMENTATION
#define DEVKIT_LIST_IMPLEMENTATION
#define DEVKIT_VIEW_IMPLEMENTATION
#define DEVKIT_HEAP_IMPLEMENTATION
#define DEVKIT_ARRAY_IMPLEMENTATION
#define DEVKIT_STRING_IMPLEMENTATION
#define DEVKIT_POINTERS_IMPLEMENTATION

#endif
#ifdef DEVKIT_MATH_IMPLEMENTATION
#define DEVKIT_MATH
#endif


// Something useful i guess

typedef __compar_fn_t DktComparator;
#ifdef DEVKIT_STRIP_PREFIXES
typedef DktComparator Comparator;
#endif






/*
 * #########
 * # FILES #
 * #########
 *
 * Quality macros that stdio.h should have 
 * to define file opening modes so you don't have
 * to memorize the string values 
 *
 * P.S. Now that i think about it, these have to be memorized like
 * the string values, so it's almost pointless...
 */

#define F_READ	         "r"
#define F_WRITE         "w"
#define F_APPEND        "a"
#define F_READ_WRITE    "r+"
#define F_WRITE_READ    "w+"
#define F_APPEND_READ   "a+"
#define F_READ_B        "rb"
#define F_WRITE_B       "wb"
#define F_APPEND_B      "ab"
#define F_READ_WRITE_B  "rb+"
#define F_WRITE_READ_B  "wb+"
#define F_APPEND_READ_B "ab+"





/*
 * ############
 * # ITERATOR #
 * ############
 */

typedef unsigned int DktSize;

#ifndef DEVKIT_NO_FOREACH

/* 
 * Definition.
 * Used for 'foreach' loops 
 */

#define DKT_ITERATOR_TEMPLATE \
	void (*advance)  (struct DktIterator *); \
	char *ptr, *end_ptr;

// Iterator interface
typedef struct DktIterator {
	DKT_ITERATOR_TEMPLATE;
} DktIterator;

// WARNING: Unused
typedef void * DktIteratorType;

#endif




/*
 * ########
 * # VIEW #
 * ########
 *
 * "Template" type for most collections in this library (except String)
 *
 */

#define DKT_VIEW_TEMPLATE	  \
	char *items;			     \
	DktSize typesize;   \
	DktSize length


typedef struct DktViewIterator {
	DKT_ITERATOR_TEMPLATE;
	DktSize typesize;
} DktViewIterator;

struct DktView;
#define DktView_(T) DktView

#ifdef __cplusplus
typedef DktView DktViewType;
#else
typedef void DktViewType;
typedef struct DktView DktView;
#endif

/*
 * INVARIANTS : 
 * - typesize must not be 0
 * - if items is nullptr, length must be 0
 *
 * All subtypes of DktView must also respect these invariants
 */
void _dkt_view_invariant (const DktViewType *);
void _dkt_view_check_overlap (const DktViewType *_a, const DktViewType *_b);

// Make an empty view
#define dkt_view_empty(T) _dkt_view_empty(sizeof(T))
DktView _dkt_view_empty (const DktSize);
// Take the full view of a view_compatible collection
DktView dkt_view_all (DktViewType *);
// Take a slice of a view_compatible collection
DktView dkt_view_of (DktViewType *, const DktSize start, const DktSize end);
// Get and set values of a view
void *       dkt_view_at (DktViewType *, const DktSize index);
const void * dkt_view_at_const (const DktViewType *, const DktSize index);

void   dkt_view_set_all    (DktViewType *, const void *__restrict value);
bool   dkt_view_contains   (const DktViewType *, const void *__restrict value);
void   dkt_view_sort       (DktViewType *, DktComparator func);
void   dkt_view_replace    (DktViewType *dest, const DktViewType *src);
void   dkt_view_replace_ptr (DktViewType *dest, const void *__restrict values);

#ifndef DEVKIT_NO_FOREACH

DktViewIterator dkt_view_iterator (const DktViewType *);
void _dkt_view_advance (DktIterator *);
const void * _dkt_view_end (const DktViewType *);

#endif

struct DktView {
	DKT_VIEW_TEMPLATE;

#ifdef __cplusplus

	DktView () = default;
	DktView (char *items, DktSize typesize, DktSize length);
	DktView (const DktView &) = default;
	auto operator = (const DktView &) -> DktView &;

	inline DktView view(DktSize start, DktSize end)             { return dkt_view_of(this, start, end); }
	inline DktView view_all()                                   { return dkt_view_all(this); }
	inline DktView view(DktSize start, DktSize end) const       { return dkt_view_of_const(this, start, end); }
	inline DktView view_all() const                             { return dkt_view_all_const(this); }

	template <typename ItemType>
	inline const ItemType & at(DktSize i) const                     { return ((ItemType*)this->items) [i]; }
	template <typename ItemType>
	inline ItemType & at(DktSize i)                                 { return ((ItemType*)this->items) [i]; }
	template <typename ItemType>
	inline void set_all (const ItemType value)                      { dkt_view_set_all(this, &value); }
	template <typename ItemType>
	inline bool contains (const ItemType value)                     { return dkt_view_contains(this, &value); }
	inline void sort (DktComparator func)                           { dkt_view_sort(this, func); }
	inline void replace (DktView src)                               { dkt_view_replace(this, &src); }
	inline void replace_ptr (const void *values)                    { dkt_view_replace_ptr(this, values); }

	inline DktViewIterator iterator() const                         { return dkt_view_iterator(this); }

#endif
};


#ifdef DEVKIT_STRIP_PREFIXES

typedef DktView View;
#define View_(T) View

#define view_empty       dkt_view_empty

#ifdef __cplusplus

constexpr auto view_all        = dkt_view_all;
constexpr auto view_of         = dkt_view_of;
constexpr auto view_at         = dkt_view_at;
constexpr auto view_all_const  = dkt_view_all_const;
constexpr auto view_of_const   = dkt_view_of_const;
constexpr auto view_at_const   = dkt_view_at_const;
constexpr auto view_set_all    = dkt_view_set_all;
constexpr auto view_contains   = dkt_view_contains;
constexpr auto view_sort       = dkt_view_sort;
constexpr auto view_replace    = dkt_view_replace;
constexpr auto view_replace_ptr = dkt_view_replace_ptr;

#else

#define view_all         dkt_view_all
#define view_of          dkt_view_of
#define view_at          dkt_view_at
#define view_all_const   dkt_view_all_const
#define view_of_const    dkt_view_of_const
#define view_at_const    dkt_view_at_const
#define view_set_all     dkt_view_set_all
#define view_contains    dkt_view_contains
#define view_sort        dkt_view_sort
#define view_replace     dkt_view_replace
#define view_replace_ptr dkt_view_replace_ptr

#endif

#endif






/*
 * ##########
 * # STRING #
 * ##########
 */

typedef struct DktString DktString;
typedef struct DktStringView DktStringView;
#ifndef __cplusplus
typedef void DktStringViewType;
#else
typedef DktStringView DktStringViewType;
#endif

/*
 * INVARIANTS for StringView:
 * - if items is nullptr, length must be 0
 *
 * INVARIANTS for String:
 * - Same as StringView
 * - items is nullptr <=> capacity must be 0
 * - capacity >= length
 */

void _dkt_str_invariant (const DktString *);
void _dkt_str_view_invariant (const DktStringViewType *);


/* Declarations */

DktString dkt_str_new     (const char *text);
DktString dkt_str_buffer  (const DktSize init_size);
DktString dkt_str_copy    (const DktString *);
DktString dkt_str_release (DktString *);
void      dkt_str_free    (const DktString *);

DktStringView dkt_str_view_all (const DktStringViewType *);
DktStringView dkt_str_view     (const DktStringViewType *, const DktSize start, const DktSize end);
char *        dkt_str_at (DktStringViewType *, const DktSize);
const char *  dkt_str_at_const (const DktStringViewType *, const DktSize);

const char * dkt_str_cstr (const DktStringViewType *s);

void dkt_str_init (DktString *s, const char *text);

void dkt_str_put     (DktString *, const char);
void dkt_str_append  (DktString *, const DktStringViewType *);
void dkt_str_cappend	(DktString *, const char *s);
void dkt_str_reverse (DktStringViewType *);
void dkt_str_reserve (DktString *, DktSize n);
void dkt_str_clear   (DktString *);

int dkt_str_cmp (const DktStringViewType *a, const DktStringViewType *b);

#ifndef DEVKIT_NO_FOREACH
DktIterator	dkt_str_iterator	(const DktStringViewType *);
void _dkt_str_advance (DktIterator *);
#endif

#define DKT_STRING_VIEW_TEMPLATE \
	char *items; \
	DktSize length

#define DKT_STRING_TEMPLATE \
	char *items; \
	DktSize length; \
	DktSize capacity

struct DktStringView {
	DKT_STRING_VIEW_TEMPLATE;

#ifdef __cplusplus

	DktStringView ();
	DktStringView (char *items, const DktSize length);
	DktStringView (char *text);

	DktStringView (const DktStringView &) = default;
	auto operator = (const DktStringView &) -> DktStringView & = default;

	~DktStringView() = default;

	auto operator [] (const DktSize) -> char &;
	auto operator [] (const DktSize) const -> const char &;

	inline DktStringView 
		view (DktSize start, DktSize end)                { return dkt_str_view(this, start, end); } 
	inline DktStringView 
		view_all ()                                      { return dkt_str_view_all(this); }
	inline const DktStringView 
		view (DktSize start, DktSize end) const          { return dkt_str_view(this, start, end); }
	inline const DktStringView 
		view_all () const                                   { return dkt_str_view_all(this); }
	inline int cmp (const DktStringView &other) const      { return dkt_str_cmp(this, &other); }
	inline char & at (const DktSize i)                     { return *dkt_str_at(this, i); }
	inline const char & at (const DktSize i) const         { return *dkt_str_at_const(this, i); }

	inline DktIterator iterator() const { return dkt_str_iterator((DktStringView *)this); }

#endif
};

#ifndef __cplusplus
struct DktString {
	DKT_STRING_TEMPLATE;
#else
struct DktString : DktStringView {
	DktSize capacity;

	DktString ();
	DktString (char *items, DktSize length, DktSize capacity);
	DktString (const char *text);
	explicit DktString (const DktStringView &);

	inline DktString release()                      { return dkt_str_release(this); }
	inline DktString copy() const                   { return dkt_str_copy(this); }

	inline void free() const                   { dkt_str_free(this); }
	inline void clear()                        { dkt_str_clear(this); }
	inline const char * cstr() const           { return this->items; }

	inline void append  (DktStringView &v)   { dkt_str_append(this, &v); }
	inline void cappend (const char *cstr)   { dkt_str_cappend(this, cstr); }

	inline void reverse ()                   { dkt_str_reverse(this); };

#endif
};


#ifdef DEVKIT_STRIP_PREFIXES

typedef DktString String;
typedef DktStringView StringView;
typedef DktStringViewType StringViewType;

#define str_new			dkt_str_new

#ifdef __cplusplus

constexpr auto str_buffer		= dkt_str_buffer;
constexpr auto str_init		   = dkt_str_init;
constexpr auto str_append		= dkt_str_append;
constexpr auto str_cappend		= dkt_str_cappend;
constexpr auto str_copy		   = dkt_str_copy;
constexpr auto str_at         = dkt_str_at;
constexpr auto str_view		   = dkt_str_view;
constexpr auto str_view_all   = dkt_str_view;
constexpr auto str_reverse 	= dkt_str_reverse;
constexpr auto str_release    = dkt_str_release;
constexpr auto str_free		   = dkt_str_free;
constexpr auto str_cstr		   = dkt_str_cstr;
constexpr auto str_cmp        = dkt_str_cmp;
constexpr auto str_clear      = dkt_str_clear;

#else

#define str_buffer      dkt_str_buffer
#define str_init		   dkt_str_init
#define str_append		dkt_str_append
#define str_cappend		dkt_str_cappend
#define str_copy		   dkt_str_copy
#define str_at          dkt_str_at
#define str_view		   dkt_str_view
#define str_view_all    dkt_str_view
#define str_reverse 	   dkt_str_reverse
#define str_release 	   dkt_str_release
#define str_free		   dkt_str_free
#define str_cstr		   dkt_str_cstr
#define str_cmp			dkt_str_cmp
#define str_clear			dkt_str_clear

#endif

#endif








/*
 * #########
 * # ARRAY #
 * #########
 */

#ifdef DEVKIT_ARRAY_IMPLEMENTATION
#ifndef DEVKIT_VIEW_IMPLEMENTATION
#define DEVKIT_VIEW_IMPLEMENTATION
#endif
#endif

struct DktArray;
typedef struct DktArray DktArray;
#define DktArray_(T) DktArray

#define DKT_ARR_SIZE(T, capacity) (sizeof(DktArray) + sizeof(T)*(capacity))


/* Allocates a new DktArray on the heap */
#define dkt_arr_empty(type) dkt_arr_new(type, (0))
#define dkt_arr_new(type, length) _dkt_arr_new(sizeof(type), (length))
DktArray _dkt_arr_new (const DktSize typesize, const DktSize length);

DktArray dkt_arr_from_view (const DktViewType *);
DktArray dkt_arr_copy (const DktArray *);

#define dkt_arr_init(arr_ptr, type, length) _dkt_arr_init((arr_ptr), sizeof(type), (length));
void _dkt_arr_init        (DktArray *, const DktSize typesize, const DktSize length);
void dkt_arr_init_values (DktArray *, const void *const values);

void *       dkt_arr_at   (DktArray *, const DktSize index);
const void * dkt_arr_at_const (const DktArray *, const DktSize index);
DktView      dkt_arr_view (DktArray *);

// Concatenates 'array' and 'other' and copies the buffer into 'dest'.
// NOTE: arrays must be of same type
DktArray dkt_arr_concat  (const DktArray *, const DktViewType *);
DktArray dkt_arr_release (DktArray *);
// Deallocates item buffer of 'array' if allocated on heap using the standard library,
// sets all array values to 0
void     dkt_arr_free    (const DktArray *);


#define DKT_ARRAY_TEMPLATE DKT_VIEW_TEMPLATE

#ifndef __cplusplus
struct DktArray {
	DKT_ARRAY_TEMPLATE;
};
#else
struct DktArray : DktView {

	DktArray ();
	DktArray (char *items, size_t typesize, DktSize length);
	explicit DktArray (const DktView &v);

	inline auto release() -> DktArray                          { return dkt_arr_release(this); }
	inline DktArray copy() const                                   { return dkt_arr_copy(this); }
	inline DktArray concat (const DktView &v) const                { return dkt_arr_concat(this, &v); }
	inline DktView view()                                         { return dkt_arr_view (this); }
	inline DktView view() const                                   { return dkt_arr_view_const (this); }
	inline void free() const                                   { dkt_arr_free(this); }
};
#endif


#ifdef DEVKIT_STRIP_PREFIXES

typedef DktArray Array;
#define Array_(T) Array

#define ARR_SIZE DKT_ARR_SIZE

#define arr_empty    dkt_arr_empty
#define arr_new      dkt_arr_new
#define arr_init     dkt_arr_init

#ifdef __cplusplus
constexpr auto arr_init_values = dkt_arr_init_values;
constexpr auto arr_view        = dkt_arr_view;
constexpr auto arr_at          = dkt_arr_at;
constexpr auto arr_from_view   = dkt_arr_from_view;
constexpr auto arr_concat      = dkt_arr_concat;
constexpr auto arr_free        = dkt_arr_free;
constexpr auto arr_release     = dkt_arr_release;
constexpr auto arr_at_const    = dkt_arr_at_const;
constexpr auto arr_view_const  = dkt_arr_view_const;

#else
#define arr_init_values	 dkt_arr_init_values
#define arr_view         dkt_arr_view
#define arr_from_view    dkt_arr_from_view
#define arr_at           dkt_arr_at
#define arr_concat       dkt_arr_concat
#define arr_free         dkt_arr_free
#define arr_release      dkt_arr_release
#define arr_at_const     dkt_arr_at_const;
#define arr_view_const   dkt_arr_view_const;
#endif

#endif





/*
 * #########
 * # STACK #
 * #########
 */


typedef struct DktStack DktStack;
#define DktStack_(T) DktStack

#ifndef __cplusplus
typedef void DktStackType;
#else
typedef DktStack DktStackType;
#endif

/*
 * INVARIANTS:
 * - Same as View
 * - items = nullptr => capacity = 0
 * - length <= capacity
 */
void _dkt_stack_invariant (const DktStackType *);

#define dkt_stack_empty(T) dkt_stack_new(T, 0)
#define dkt_stack_new(T, capacity) _dkt_stack_new(sizeof(T), (capacity))
DktStack _dkt_stack_new (const DktSize typesize, const DktSize capacity);
DktStack dkt_stack_from_view (const DktViewType *);
DktStack dkt_stack_copy (DktStackType *);

#define dkt_stack_init (stack, type, capacity) _dkt_stack_init((stack), sizeof(type), (capacity))
void   _dkt_stack_init (DktStackType *, const DktSize typesize, const DktSize capacity);
void   dkt_stack_push (DktStackType *, const void *__restrict value);
void   dkt_stack_push_n (DktStackType *, DktSize n, const void *__restrict values);
void   dkt_stack_concat (DktStackType *, const DktViewType *);
void   dkt_stack_reserve (DktStackType *, DktSize n);
void   dkt_stack_pop  (DktStackType *, void *__restrict dest);
void * dkt_stack_top  (DktStackType *);
const void * dkt_stack_top_const  (const DktStackType *);
void   dkt_stack_trim (DktStackType *);
void   dkt_stack_clear (DktStackType *);
void   dkt_stack_free (DktStackType *);
DktView dkt_stack_view (DktStack *);

DktStack dkt_stack_release (DktStack *);

#define DKT_STACK_TEMPLATE \
	DKT_VIEW_TEMPLATE; \
	DktSize capacity

#ifndef __cplusplus
struct DktStack {
	DKT_STACK_TEMPLATE;
};
#else
struct DktStack : DktView {
	DktSize capacity;

	DktStack () = default;
	DktStack (char *items, DktSize typesize, DktSize length, DktSize capacity);
   DktStack (const DktStack &) = default;
	explicit DktStack (const DktView &);

	inline DktStack release()                                             {return dkt_stack_release(this);}
	template <typename T>
	inline void init (const DktSize capacity) {_dkt_stack_init(this, sizeof(T), capacity);}
   inline DktStack copy ()                                               {return dkt_stack_copy(this);}

	template <typename T>
	inline void push (const T& value)                               {dkt_stack_push(this, &value);}
	template <typename T>
	inline void push_n (DktSize n, const T values[])                {dkt_stack_push_n(this, values);}
	template <typename T>
	inline const T & top () const                                   {return *(T*)dkt_stack_top_const(this);}
	template <typename T>
	inline T & top ()                                               {return *(T*)dkt_stack_top(this);}

	inline void concat (const DktViewType &v)                       {dkt_stack_concat(this, &v);}
	inline void reserve (DktSize n)                                 {dkt_stack_reserve(this, n);}
	inline void pop (void* dest)                                    {dkt_stack_pop(this, dest);}
	inline void trim ()                                             {dkt_stack_trim(this);}
	inline void free ()                                             {dkt_stack_free(this);}
};
#endif

#ifdef DEVKIT_STRIP_PREFIXES
#ifndef __cplusplus
#define stack_empty   dkt_stack_empty
#define stack_new     dkt_stack_new
#define stack_init    dkt_stack_init
#define stack_push    dkt_stack_push
#define stack_reserve dkt_stack_reserve
#define stack_pop     dkt_stack_pop
#define stack_top     dkt_stack_top
#define stack_trim    dkt_stack_trim
#define stack_free    dkt_stack_free
#define stack_release dkt_stack_release
#define stack_view    dkt_stack_view

#else
#define stack_empty   dkt_stack_empty
#define stack_new     dkt_stack_new
#define stack_init    dkt_stack_init
constexpr auto stack_push    = dkt_stack_push;
constexpr auto stack_reserve = dkt_stack_reserve;
constexpr auto stack_pop     = dkt_stack_pop;
constexpr auto stack_top     = dkt_stack_top;
constexpr auto stack_trim    = dkt_stack_trim;
constexpr auto stack_free    = dkt_stack_free;
constexpr auto stack_release = dkt_stack_release;
constexpr auto stack_view    = dkt_stack_view;

#endif
#endif






/*
 * ########
 * # LIST #
 * ########
 */

#ifdef DEVKIT_LIST_IMPLEMENTATION
#ifndef DEVKIT_VIEW_IMPLEMENTATION
#define DEVKIT_VIEW_IMPLEMENTATION
#endif
#ifndef DEVKIT_STACK_IMPLEMENTATION
#define DEVKIT_STACK_IMPLEMENTATION
#endif
#endif

// An approach to variable length arrays in C.
struct DktList;
typedef struct DktList DktList;
#define DktList_(T) DktList

#define DKT_LIST_SIZE(T, capacity) (sizeof(DktList) + sizeof(T)*(capacity))
#define DKT_LIST_MIN_CAPACITY 10


/*
 * INVARIANTS:
 * - Same as DktStack
 */
void _dkt_list_invariant (const DktList *);

// Creates a new list
#define dkt_list_empty(type) ((DktList) {nullptr, sizeof(type), 0})
#define dkt_list_new(type, capacity) _dkt_list_new( sizeof(type), (capacity))
DktList _dkt_list_new	(DktSize typesize, DktSize capacity);

#define dkt_list_init(list, type, capacity) _dkt_list_init((list), (type), (capacity))
void _dkt_list_init (DktList *, const DktSize typesize, const DktSize capacity);

// Makes a copy of this list/view
DktList dkt_list_from_view	(const DktViewType *);
DktList dkt_list_copy      (const DktList *);
// List destructor: calls 'free' on items, struct is set to 0
void dkt_list_free	(const DktList *);

void * dkt_list_at   (DktList *, DktSize i);
void * dkt_list_back (DktList *);
const void * dkt_list_at_const   (const DktList *, DktSize i);
const void * dkt_list_back_const (const DktList *);

// Add 'nitems' items from 'values' to 'list'
void dkt_list_push_n	(DktList *l, const DktSize n, const void *__restrict values);
// Add one item 'value' to list
void dkt_list_push (DktList *l, const void *__restrict value);
// Insert 'nitems' of 'values' in 'list' at 'index'
void dkt_list_insert_n	(DktList *l, DktSize index, DktSize n, const void *__restrict values);
inline void dkt_list_insert (DktList *l, const DktSize index, const void *const value) { dkt_list_insert_n( l, index, 1, value); }
// Remove item at 'index' from 'list' and copy it to 'dest'.
// If 'dest' is null, the value isn't copied
void dkt_list_remove	(void *dest, DktList *l, const DktSize index);
void dkt_list_pop	   (void *dest, DktList *l);
// Remove 'nitems' items at 'indices' in 'list', copying them into 'dest' if not null
void dkt_list_remove_n	(void *__restrict dest, DktList *l, const DktSize n, const DktSize *__restrict indices);
// Add the items of 'src' to 'dest'. Lists must have same item type.
// If concatenation is successful, returns true
void dkt_list_concat  (DktList *__restrict dest, const DktViewType *__restrict src);
void dkt_list_clear   (DktList *l);
// Allocate more space for 'list' to increase its capacity to 'new_capacity'
void dkt_list_reserve  (DktList *l, DktSize n);
// Reduce list capacity to its length to free unneeded memory
void dkt_list_trim    (DktList *l);
DktList dkt_list_release (DktList *l);


#define DKT_LIST_TEMPLATE \
	DKT_STACK_TEMPLATE

#ifndef __cplusplus
struct DktList {
	DKT_LIST_TEMPLATE;
};
#else

struct DktList : DktStack {

	inline DktList release() const { return dkt_list_release((DktList*) this); }

	DktList () = default;
	DktList (char *items, size_t typesize, DktSize length, DktSize capacity);
   DktList (const DktList &) = default;
	explicit DktList (const DktView &);

	template <typename T>
	inline const T & top () const = delete;
	template <typename T>
	inline T & top () = delete;

	template <typename ItemType>
	inline void init (const DktSize capacity)                                     { _dkt_list_init(this, sizeof(ItemType), capacity); }
	template <typename T>
	inline const T & back () const                                                {return *(T*)dkt_stack_top_const(this);}
	template <typename T>
	inline T & back ()                                                            {return *(T*)dkt_stack_top(this);}
	template <typename T>
	inline const T & front () const                                               {return *(T*)dkt_view_at_const(this, 0);}
	template <typename T>
	inline T & front ()                                                           {return *(T*)dkt_view_at(this, 0);}

	inline DktList copy () const                                                  { return dkt_list_copy(this); }
	inline void remove  (void *dest, DktSize index)                               { dkt_list_remove(dest, this, index); }
	inline void nremove (void *dest, const DktSize n, const DktSize indices[]...) { dkt_list_remove_n(dest, this, n, indices); }
};
#endif


#ifdef DEVKIT_STRIP_PREFIXES

typedef DktList List;
#define List_(T) List

#define LIST_SIZE DKT_LIST_SIZE

#define list_empty      dkt_list_empty
#define list_new	      dkt_list_new
#define list_init	      dkt_list_init

#ifdef __cplusplus
constexpr auto list_from_view	 = dkt_list_from_view;
constexpr auto list_copy       = dkt_list_copy;
constexpr auto list_at         = dkt_list_at;
constexpr auto list_at_const   = dkt_list_at_const;
constexpr auto list_back       = dkt_list_back;
constexpr auto list_back_const = dkt_list_back_const;
constexpr auto list_free       = dkt_list_free;
constexpr auto list_push       = dkt_list_push;
constexpr auto list_push_n     = dkt_list_push_n;
constexpr auto list_insert     = dkt_list_insert;
constexpr auto list_insert_n   = dkt_list_insert_n;
constexpr auto list_remove     = dkt_list_remove;
constexpr auto list_pop        = dkt_list_pop;
constexpr auto list_remove_n   = dkt_list_remove_n;
constexpr auto list_concat     = dkt_list_concat;
constexpr auto list_reserve    = dkt_list_reserve;
constexpr auto list_trim       = dkt_list_trim;
constexpr auto list_release    = dkt_list_release;


#else

#define list_from_view	dkt_list_from_view
#define list_copy	      dkt_list_copy
#define list_at         dkt_list_at;
#define list_at_const   dkt_list_at_const;
#define list_back       dkt_list_back;
#define list_back_const dkt_list_back_const;
#define list_free	      dkt_list_free
#define list_push       dkt_list_push
#define list_push_n     dkt_list_push_n
#define list_insert     dkt_list_insert
#define list_insert_n   dkt_list_insert_n
#define list_remove     dkt_list_remove
#define list_pop        dkt_list_pop
#define list_remove_n   dkt_list_remove_n
#define list_concat     dkt_list_concat
#define list_reserve    dkt_list_reserve
#define list_trim       dkt_list_trim
#define list_release    dkt_list_release

#endif

#endif








/*
 * ############
 * # POINTERS #
 * ############
 */

#ifndef DEVKIT_NO_FOREACH

DktViewIterator _dkt_iterator (void* a, DktSize length, DktSize typesize);

#ifdef __cplusplus
template <typename T>
inline DktIterator dkt_iterator(T *a, DktSize length) { return _dkt_iterator(a, length, sizeof(*a)); }
#else
#define dkt_iterator( arr, length) _dkt_iterator( (arr), (length), (DktSize) sizeof(*(arr)))
#endif

#endif

/* Unreferences to pointer after casting */
#define dkt_unref(type) *(type*)
/* Creates a stack array of elements of 'type' */
#define dkt_ref(type, ...) ((type[]){__VA_ARGS__})

DktView _dkt_as_view (void *a, size_t length, size_t typesize);
/* Returns an heap allocated array with 'steps' rational numbers from 'start' to 'end' */
void*	_dkt_linspace (double start, double end, size_t steps, bool isfloat);
/* Returns an heap allocated array with integer numbers from 'start' to 'end - 1' */
void*	_dkt_range (long start, long end, bool islong);
/* Convenience function to free multiple pointers at once */
void	_dkt_free_all	(void **ptrs);

#ifdef __cplusplus
template <typename T>
inline DktView  dkt_as_view (T *a, DktSize length) { return _dkt_as_view(a, length, sizeof(*a)); }
inline double * dkt_linspace (double start, double end, size_t steps) { return (double*)_dkt_linspace(start, end, steps, false); }
inline float *  dkt_flinspace (double start, double end, size_t steps) { return (float*)_dkt_linspace(start, end, steps, true); }
inline int *    dkt_range (long start, long end) { return (int*)_dkt_range(start, end, false); }
inline long *   dkt_lrange (long start, long end) { return (long*)_dkt_range(start, end, true); }
inline void     dkt_free_all(void *ptrs[]...) { _dkt_free_all(ptrs); }

#else
#define dkt_as_view( arr, length)         _dkt_as_view( (arr), (length), sizeof(*(arr)))
#define dkt_linspace( start, end, steps)  (double*)_dkt_linspace( (start), (end), (steps), false)
#define dkt_flinspace( start, end, steps) (float*)_dkt_linspace( (start), (end), (steps), true)
#define dkt_range( start, end) ((int*)    (int*)_dkt_range( (start), (end), false))
#define dkt_lrange( start, end) ((long*)  (long*)_dkt_range( (start), (end), true))
#define dkt_free_all(...) _dkt_free_all( (void*[]) {__VA_ARGS__, nullptr})

#endif



#ifdef DEVKIT_STRIP_PREFIXES

#ifndef DEVKIT_NO_FOREACH
#ifdef __cplusplus
template <typename T> inline DktIterator iterator (T *a, DktSize length) {return dkt_iterator<T>;}
#else
#define iterator dkt_iterator
#endif
#endif

#ifdef __cplusplus
template <typename T> 
static inline DktView as_view (T *a, DktSize length) { return dkt_as_view(a,length); }
constexpr auto linspace  = dkt_linspace;
constexpr auto flinspace = dkt_flinspace;
constexpr auto range		 = dkt_range;
constexpr auto lrange    = dkt_lrange;
constexpr auto free_all	 = dkt_free_all;

#else
#define as_view	dkt_as_view
#define linspace	dkt_linspace
#define flinspace	dkt_flinspace
#define range		dkt_range
#define lrange		dkt_lrange
#define free_all	dkt_free_all

#endif

#define unref		dkt_unref
#define ref			dkt_ref

#endif







/*
 * ########
 * # HEAP #
 * ########
 */

#ifdef DEVKIT_HEAP_IMPLEMENTATION
#define DEVKIT_LIST_IMPLEMENTATION // Required by Heap to work (uses a list internally)
#endif

typedef DktViewIterator DktHeapIterator;
struct DktHeap;
#define DktHeap_(T) DktHeap

#ifndef __cplusplus
typedef struct DktHeap DktHeap;
#endif

/*
 * INVARIANTS:
 * - Same as DktList
 * - cmp != nullptr
 */

void _dkt_heap_invariant (const DktHeap *); 


#define DKT_HEAP_INIT_CAPACITY 10

#define dkt_heap_new(type, cmp) (_dkt_heap_new(sizeof(type), (cmp)))
DktHeap     _dkt_heap_new     (const DktSize typesize, DktComparator cmp);
#define dkt_heap_init(heap, type, cmp) _dkt_heap_init((heap), (type), (cmp))
void        _dkt_heap_init     (DktHeap *heap, const DktSize typesize, DktComparator cmp);

void        dkt_heap_push     (DktHeap *__restrict heap, const void *__restrict value);
const void*	dkt_heap_front    (const DktHeap *heap);
void        dkt_heap_pop_front   (DktHeap *__restrict heap, void *__restrict dest);
void        dkt_heap_clear    (DktHeap *heap);
void        dkt_heap_free     (DktHeap *heap);
void        dkt_heap_trim     (DktHeap *heap);

DktHeap     dkt_heap_release (DktHeap *heap);

#ifdef DEVKIT_HEAP_IMPLEMENTATION
static DktSize     _dkt_heap_cleft     (DktSize i);
static DktSize     _dkt_heap_cright    (DktSize i);
static void        _dkt_heap_move_up   (DktHeap *heap, DktSize i);
static void        _dkt_heap_move_down (DktHeap *heap, DktSize i);
static DktSize     _dkt_heap_parent    (DktSize i);
#endif

#ifndef DEVKIT_NO_FOREACH
DktHeapIterator dkt_heap_iterator (DktHeap *);
#endif


#define DKT_HEAP_TEMPLATE \
	DKT_LIST_TEMPLATE; \
	DktComparator cmp

struct DktHeap {
	DKT_HEAP_TEMPLATE;

#ifdef __cplusplus

	DktHeap (DktComparator);
	DktHeap (char *items, DktSize typesize, DktSize length, DktSize capacity, DktComparator cmp);

	inline DktHeap release()                          { return dkt_heap_release(this); }

	template <typename ItemType>
	inline void init (DktHeap *heap, DktComparator cmp) { _dkt_heap_init(heap, sizeof(ItemType), cmp); }
	template <typename ItemType>
	inline void push(const ItemType &value)           { dkt_heap_push(this, &value); }
	template <typename ItemType>
	inline auto front() const -> const ItemType &     { return *(const ItemType*) dkt_heap_front(this); }
	inline void pop_front (void *dest = nullptr)      { dkt_heap_pop_front(this, dest); }
	inline void clear()                               { dkt_heap_clear(this); }
	inline void trim()                                { dkt_heap_trim(this); }
	inline void free()                                { dkt_heap_free(this); }

	inline DktHeapIterator iterator()                            { return dkt_heap_iterator(this); }

#endif
};

#ifdef DEVKIT_STRIP_PREFIXES

typedef DktHeap Heap;
#define Heap_(T) Heap

#define heap_new	dkt_heap_new	
#define heap_init dkt_heap_init	

#ifdef __cplusplus
constexpr auto heap_push      = dkt_heap_push;
constexpr auto heap_front	   = dkt_heap_front;
constexpr auto heap_pop_front	= dkt_heap_pop_front;
constexpr auto heap_clear    	= dkt_heap_clear;
constexpr auto heap_free      = dkt_heap_free;
constexpr auto heap_trim      = dkt_heap_trim;
constexpr auto heap_release   = dkt_heap_release;

#else

#define heap_push      dkt_heap_push	
#define heap_front     dkt_heap_front	
#define heap_pop_front dkt_heap_pop_front
#define heap_clear     dkt_heap_clear
#define heap_free      dkt_heap_free	
#define heap_trim      dkt_heap_trim	
#define heap_release   dkt_heap_release
#endif

#endif







/*
 * #######
 * # SET #
 * #######
 */


typedef size_t (*DktHash)(const void *, const size_t);

struct _dkt_set_bucket { unsigned char length; };

typedef struct {
	DKT_ITERATOR_TEMPLATE;
	struct _dkt_set_bucket *bucket;
	DktSize typesize;
} DktSetIterator;

struct DktSet;
typedef struct DktSet DktSet;
#define DktSet_(T) DktSet

#define DKT_SET_GROW_FACTOR 2

/*
 * INVARIANTS:
 * - typesize != 0
 * - if nbuckets == 0, items must be nullptr
 * - hash function != nullptr
 */

void _dkt_set_invariant (const DktSet *);

// I do not recommend to use this, because it is really bad
size_t DKT_DEFAULT_HASH(const void *ptr, const size_t size);

#define dkt_set_new(type, hash_func) _dkt_set_new(sizeof(type), (hash_func))
DktSet _dkt_set_new     (DktSize typesize, DktHash hash);
#define dkt_set_init(set, type, hash) _dkt_set_init((set), (type), (hash))
void   _dkt_set_init    (DktSet *, DktSize typesize, DktHash hash);
bool    dkt_set_add      (DktSet *, const void *value);
bool    dkt_set_remove   (DktSet *, const void *value);
bool    dkt_set_contains (DktSet *, const void *value);
DktSize dkt_set_size     (const DktSet *);
DktSet  dkt_set_copy     (const DktSet *);
void    dkt_set_clear    (DktSet *);
void    dkt_set_free     (DktSet *);
DktSet  dkt_set_release  (DktSet *);

#ifdef DEVKIT_SET_IMPLEMENTATION
void   _dkt_set_grow    (DktSet *set);
#endif

#ifndef DEVKIT_NO_FOREACH

void _dkt_set_advance (DktIterator *);
DktSetIterator dkt_set_iterator (const DktSet *);

#endif


#define DKT_SET_TEMPLATE \
	struct _dkt_set_bucket *items; \
	DktHash hash; \
	DktSize nbuckets; \
	DktSize typesize

struct DktSet {
	DKT_SET_TEMPLATE;

#ifdef __cplusplus
	DktSet ();
	DktSet (_dkt_set_bucket *, DktHash, DktSize nbuckets, DktSize typesize);

	template <typename ItemType>
	inline void init (DktHash hash = DKT_DEFAULT_HASH)  { dkt_set_init(this, sizeof(ItemType), hash); }

	inline DktSet release()                             { return dkt_set_release(this); }
	inline DktSet copy () const                           { return dkt_set_copy(this); }

	template <typename ItemType>
	inline bool add (const ItemType &value)             { return dkt_set_add(this, &value); }
	template <typename ItemType>
	inline bool remove (const ItemType &value)          { return dkt_set_remove(this, &value); }
	template <typename ItemType>
	inline bool contains (const ItemType &value) const  { return dkt_set_contains(this, &value); }
	inline void free ()                                 { dkt_set_free(this); }
	inline void clear ()                                { dkt_set_clear(this); }
	inline DktSize size () const                           { return dkt_set_size(this); }

	inline DktSetIterator iterator() const              { return dkt_set_iterator(this); }

#endif
};


#ifdef DEVKIT_STRIP_PREFIXES

typedef DktSet Set;
#define Set_(T) Set

#define set_new  dkt_set_new
#define set_init dkt_set_init

#ifdef __cplusplus
constexpr auto set_add      = dkt_set_add;
constexpr auto set_remove   = dkt_set_remove;
constexpr auto set_contains = dkt_set_contains;
constexpr auto set_copy     = dkt_set_copy;
constexpr auto set_clear    = dkt_set_clear;
constexpr auto set_size     = dkt_set_size;
constexpr auto set_free     = dkt_set_free;
constexpr auto set_release  = dkt_set_release;

#else
#define set_add      dkt_set_add
#define set_remove   dkt_set_remove
#define set_contains dkt_set_contains
#define set_clear    dkt_set_clear
#define set_copy     dkt_set_copy
#define set_size     dkt_set_size
#define set_free     dkt_set_free
#define set_release  dkt_set_release

#endif

#endif



/*
 * #######
 * # MAP #
 * #######
 */


#ifdef DEVKIT_MAP_IMPLEMENTATION
// Partially reuse set implementation
#define DEVKIT_SET_IMPLEMENTATION
#endif

#define DKT_MAP_TEMPLATE \
	DKT_SET_TEMPLATE; \
	DktSize key_typesize; \
	DktSize value_typesize
	
struct DktMap;
typedef struct DktMap DktMap;
#define DktMap_(Kt, Vt) DktMap

/*
 * INVARIANTS:
 * - same as DktSet
 * - key and value typesizes must be >= 0
 * - key size + value size <= typesize
 */

void _dkt_map_invariant (const DktMap *);

#define DktPair(key_t, value_t) struct { key_t key; value_t value; }

#define dkt_map_new(key_t, value_t, hash) _dkt_map_new(sizeof(key_t), sizeof(value_t), (hash))
DktMap  _dkt_map_new     (const DktSize key_t, const DktSize value_t, const DktHash);
#define dkt_map_init(map, key_t, value_t, hash) _dkt_map_init((map), sizeof(key_t), sizeof(value_t), (hash))
void    _dkt_map_init    (DktMap *, const DktSize key_t, const DktSize value_t, DktHash hash);
// Make a copy this map
DktMap  dkt_map_copy     (const DktMap *);
// Add a new key - value pair to the map, returns false if key is already present
bool    dkt_map_add      (DktMap *map, const void *key, const void *value);
bool    dkt_map_remove   (DktMap *map, const void *key);
bool    dkt_map_contains (const DktMap *map, const void *key);
// Change the value of a key (return true), or add it if not present (return false)
bool    dkt_map_set      (DktMap *map, const void *key, const void *value);
// Get a pointer to the value associated with key, returns nullptr if missing
void *  dkt_map_get      (const DktMap *map, const void *key);
void    dkt_map_clear    (DktMap *map);
void    dkt_map_free     (DktMap *map);
DktSize dkt_map_size     (const DktMap *map);
DktMap  dkt_map_release  (DktMap *map);

#ifdef DEVKIT_MAP_IMPLEMENTATION
DktSize _dkt_map_alignment (const DktSize key_t, const DktSize value_t);
DktSize _dkt_map_pair_size (const DktSize kt, const DktSize vt);
void    _dkt_map_grow      (DktMap *);
#endif

#ifndef DEVKIT_NO_FOREACH

DktSetIterator dkt_map_iterator (const DktMap *);

#endif

struct DktMap {
	DKT_MAP_TEMPLATE;

#ifdef __cplusplus

	DktMap (DktHash = DKT_DEFAULT_HASH);
	DktMap ( 
		struct _dkt_set_bucket *items, 
		DktHash hash,     DktSize nbuckets, 
		DktSize typesize, DktSize key_typesize, 
		DktSize value_typesize
	);

	inline DktMap release()                             { return dkt_map_release(this); }
	inline DktMap copy () const                         { return dkt_map_copy(this); }

	template <typename kt, typename vt>
	inline void init (DktHash hash = nullptr)           { return _dkt_map_init(this, sizeof(kt), sizeof(vt), hash); }
	template <typename kt, typename vt>
	inline bool add (const kt &key, const vt &value)    { return dkt_map_add(this, &key, &value); }
	template <typename kt, typename vt>
	inline bool set (const kt &key, const vt &value)    { return dkt_map_set(this, &key, &value); }
	template <typename kt>
	inline bool remove (const kt &key)                  { return dkt_map_remove(this, &key); }
	template <typename kt>
	inline bool contains (const kt &key) const          { return dkt_map_contains(this, &key); }
	inline void clear ()                                { dkt_map_clear(this); }
	inline void free ()                                 { dkt_map_free(this); }
	inline DktSize size () const                        { return dkt_map_size (this); }

	template <typename vt, typename kt>
	inline const vt * get (const kt &key)               { return (vt*)dkt_map_get(this, &key); }

	inline DktSetIterator iterator () const             { return dkt_map_iterator(this); }

#endif

};


#ifdef DEVKIT_STRIP_PREFIXES

typedef DktMap Map;
#define Map_(T) Map

#define map_new dkt_map_new

#ifdef __cplusplus
constexpr auto map_add      = dkt_map_add;
constexpr auto map_get      = dkt_map_get;
constexpr auto map_set      = dkt_map_set;
constexpr auto map_remove   = dkt_map_remove;
constexpr auto map_contains = dkt_map_contains;
constexpr auto map_size     = dkt_map_size;
constexpr auto map_free     = dkt_map_free;
constexpr auto map_release  = dkt_map_release;

#else
#define map_add      dkt_map_add
#define map_get      dkt_map_get
#define map_set      dkt_map_set
#define map_remove   dkt_map_remove
#define map_contains dkt_map_contains
#define map_size     dkt_map_size
#define map_free     dkt_map_free
#define map_release  dkt_map_release

#endif
#endif




/*
 * ########
 * # MATH #
 * ########
 */

#ifdef DEVKIT_MATH // Math module flag condition

#ifdef __cplusplus
#include <cmath>
#else
#include <math.h>
#endif

#ifdef DEVKIT_MATH_USE_DOUBLE
typedef double DktFloat;
#else
typedef float DktFloat;
#endif


/*
 * Stack allocated types
 */

struct DktVec2;
struct DktVec3;

typedef struct DktVec2 DktVec2;
typedef struct DktVec3 DktVec3;


/*
 * Heap allocated types
 */
struct DktVector;
struct DktMatrix;

typedef struct DktVector DktVector;
typedef struct DktMatrix DktMatrix;

typedef DktIterator DktVectorIterator;


#ifndef DEVKIT_NO_FOREACH

void _dkt_vec_advance (DktVectorIterator *);
DktVectorIterator dkt_vec_iterator (DktVector *);
DktVectorIterator dkt_mat_iterator (DktMatrix *);

#define _DEVKIT_MATH_ITERABLES \
	DktVector:	dkt_vec_iterator, \
	DktMatrix:	dkt_mat_iterator,
#endif

// TODO: Add debug checks to functions

void _dkt_vec_invariant (const DktVector);
void _dkt_mat_invariant (const DktMatrix);

// VEC2
DktVec2 dkt_vec2_new    (DktFloat x, DktFloat y);
void    dkt_vec2_sum    (DktVec2 *, DktVec2 v);
void    dkt_vec2_sub    (DktVec2 *, DktVec2 v);
void    dkt_vec2_scale  (DktVec2 *, DktFloat scale);
bool    dkt_vec2_equals (const DktVec2, const DktVec2);
// Returns the module of this vector
DktFloat dkt_vec2_mod (DktVec2 v);

// VEC3
DktVec3 dkt_vec3_new   (DktFloat x, DktFloat y, DktFloat z);
void    dkt_vec3_sum   (DktVec3 *, DktVec3 v);
void    dkt_vec3_sub   (DktVec3 *, DktVec3 v);
void    dkt_vec3_scale (DktVec3 *, DktFloat scale);
bool    dkt_vec3_equals (const DktVec3 a, const DktVec3 b);
// Returns the module of this vector
DktFloat		dkt_vec3_mod	(DktVec3 v);

// VECTOR

// Creates a new vector of zeros
DktVector	dkt_vec_new	(const DktSize length);
// Initializes allocation of vector with values
void      dkt_vec_init        (DktVector *, const DktSize length, DktFloat values[]);
// Initializes allocation of vector with values. Values must have (at least) as many
// items as the vector dimensions
void      dkt_vec_init_values (DktVector *, DktFloat values[]);
// Frees the vector data
void      dkt_vec_free (DktVector *);
// Creates a copy of the vector
DktVector dkt_vec_copy (const DktVector *);
// Access values of vector
DktFloat*  dkt_vec_at     (DktVector *, const DktSize index);
// Checks whether two vectors are equal
bool      dkt_vec_equals	(const DktVector *, const DktVector *other);
// In place sum to this vector. Other is unchanged
void      dkt_vec_sum    (DktVector *, const DktVector *other);
// In place subtraction to this vector. Other is unchanged
void      dkt_vec_sub    (DktVector *, const DktVector *other);
// In place scalar multiplication
void      dkt_vec_scale  (DktVector *, const DktFloat scalar);
// Checks whether this vector is all zeros
bool      dkt_vec_iszero (const DktVector *);

DktVector dkt_vec_release (DktVector *);

// MATRIX

// Creates a ('rows'×'cols') matrix of zeros
DktMatrix   dkt_mat_new       (DktSize rows, DktSize columns);
// Initialises this matrix with 'values'
void			dkt_mat_init		(DktMatrix *, const DktSize cols, const DktSize rows, DktFloat values[]);
void			dkt_mat_init_values	(DktMatrix *m, DktFloat values[]);
// Deallocates block of memory allocated for matrix data.
// If this matrix struct was created on the heap, the use of this function
// will segfault
void			dkt_mat_free	(DktMatrix *);
// Clones the matrix with its data
DktMatrix	dkt_mat_copy	(const DktMatrix *);
// Access values of matrix at ('row', 'col')
DktFloat* dkt_mat_at (DktMatrix *, DktSize col, DktSize row);
// Adds 'mat' to this matrix
void dkt_mat_sum     (DktMatrix *, DktMatrix *other);
// Subtracts 'mat' to this matrix
void dkt_mat_sub     (DktMatrix *, DktMatrix *other);
void dkt_mat_scale   (DktMatrix *, const DktFloat scalar);
// Creates a new matrix from the matrix multiplication of A and B
void dkt_mat_mul (DktMatrix *__restrict out, const DktMatrix *A, const DktMatrix *B);

// Transposes a matrix.
// This function assumes the matrix is square-shaped. Be careful!
void dkt_mat_transpose	(DktMatrix *);
// Checks whether A and B are equal
bool dkt_mat_equals	(const DktMatrix *A, const DktMatrix *B);
// Checks whether the matrix is full of zeros
bool dkt_mat_iszero	(const DktMatrix *);
// Release ownership of data and return the Matrix struct as an rvalue
DktMatrix dkt_mat_release (DktMatrix *);

// Matrix - Vector conversion functions

DktVector dkt_vec2_to_vec (DktVec2);
DktVector dkt_vec3_to_vec (DktVec3);
// Copy semantics also here
DktVec2   dkt_mat_to_vec2 (const DktMatrix *);
DktVec3 	 dkt_mat_to_vec3 (const DktMatrix *);
DktVec2	 dkt_vec_to_vec2 (const DktVector *);
DktVec3 	 dkt_vec_to_vec3 (const DktVector *);
// These have REFERENCE semantics: data is not copied
DktMatrix dkt_vec_as_mat  (const DktVector *);
DktVector dkt_mat_as_vec  (const DktMatrix *);


struct DktVec2 {
	DktFloat x, y;

#ifdef __cplusplus
	inline auto operator += (const DktVec2 &v) -> DktVec2 & { dkt_vec2_sum(this, v); return *this; }
	inline auto operator -= (const DktVec2 &v) -> DktVec2 & { dkt_vec2_sub(this, v); return *this; }
	inline auto operator *= (DktFloat f) -> DktVec2 & { dkt_vec2_scale(this, f); return *this; }

	inline auto operator == (const DktVec2 &v) const -> bool { return dkt_vec2_equals(*this, v); }
#endif
};

struct DktVec3 {
	DktFloat x, y, z;

#ifdef __cplusplus
	inline auto operator += (const DktVec3 &v) -> DktVec3 & { dkt_vec3_sum(this, v); return *this; }
	inline auto operator -= (const DktVec3 &v) -> DktVec3 & { dkt_vec3_sub(this, v); return *this; }
	inline auto operator *= (DktFloat f) -> DktVec3 & { dkt_vec3_scale(this, f); return *this; }
	inline auto operator == (const DktVec3 &v) -> bool { return dkt_vec3_equals(*this, v); }
#endif
};

struct DktVector {

	DktFloat *items;
	DktSize length;

#ifdef __cplusplus

	DktVector () = default;
	DktVector (DktFloat *items, DktSize length);
	DktVector (const DktVector &) = default;
	explicit DktVector (DktSize);

	inline DktVector copy() const                        { return dkt_vec_copy(this); }
	inline DktVector release()                           { return dkt_vec_release(this); }

	inline auto at (const DktSize i) const -> const DktFloat &   { return items[i]; }
	inline auto at (const DktSize i) -> DktFloat &               { return items[i]; }
	inline auto sum    (const DktVector &v)    -> DktVector &    { dkt_vec_sum(this, &v); return *this; }
	inline auto sub    (const DktVector &v)    -> DktVector &    { dkt_vec_sub(this, &v); return *this; }
	inline auto scale  (const DktFloat scalar) -> DktVector &    { dkt_vec_scale(this, scalar); return *this; }
	inline bool equals (const DktVector &v) const    { return dkt_vec_equals(this, &v); }
	inline bool iszero () const                   { return dkt_vec_iszero(this); }

	auto operator [] (const DktSize) -> DktFloat &;
	auto operator [] (const DktSize) const -> const DktFloat &;

	auto operator += (const DktVector &v) -> DktVector &;
	auto operator *= (const DktFloat &scalar) -> DktVector &;
	auto operator == (const DktVector &v) const -> bool;
#endif
};

#ifndef __cplusplus
struct DktMatrix {
	DktFloat *items;
	DktSize length;
	DktSize rows, columns;
};
#else
typedef struct DktMatrix : DktVector {
	DktSize rows, columns;

	DktMatrix () = default;
	DktMatrix (DktFloat *items, DktSize length, DktSize rows, DktSize cols);
	DktMatrix (const DktMatrix &) = default;
	explicit DktMatrix (DktSize rows, DktSize cols);

	DktMatrix copy() const                           { return dkt_mat_copy(this); }
	DktMatrix release()                              { return dkt_mat_release(this); }

	const DktFloat & at (DktSize row, DktSize col) const   { return items[columns*row + col]; }
	      DktFloat & at (DktSize row, DktSize col)         { return items[columns*row + col]; }
	inline auto sum    (const DktMatrix &v)    -> DktMatrix &    { dkt_vec_sum(this, &v); return *this; }
	inline auto sub    (const DktMatrix &v)    -> DktMatrix &    { dkt_vec_sub(this, &v); return *this; }
	inline auto scale  (const DktFloat scalar) -> DktMatrix &    { dkt_vec_scale(this, scalar); return *this; }

	inline auto transpose() -> DktMatrix &           { dkt_mat_transpose(this); return *this; }

	// DktMatrix & operator [] (const DktSize) = delete;
#if __cplusplus > 202300L
	DktFloat & operator [] (const DktSize row, const DktSize col);
#endif

	auto operator += (const DktMatrix &v)     -> DktMatrix &;
	auto operator *= (const DktFloat &scalar) -> DktMatrix &;
	auto operator ~ () -> DktMatrix &;
	auto operator == (const DktMatrix &v) const -> bool;

} DktMatrix;
#endif

#ifdef DEVKIT_STRIP_PREFIXES

typedef DktVec2 Vec2;
typedef DktVec3 Vec3;
typedef DktVector Vector;
typedef DktMatrix Matrix;

#ifdef __cplusplus
constexpr auto vec2_new        = dkt_vec2_new;
constexpr auto vec3_new        = dkt_vec3_new;
constexpr auto vec_new         = dkt_vec_new;
constexpr auto mat_new         = dkt_mat_new;

constexpr auto vec2_sum        = dkt_vec2_sum;
constexpr auto vec2_sub        = dkt_vec2_sub;
constexpr auto vec2_scale      = dkt_vec2_scale;
constexpr auto vec2_mod        = dkt_vec2_mod;

constexpr auto vec3_sum        = dkt_vec3_sum;
constexpr auto vec3_sub        = dkt_vec3_sub;
constexpr auto vec3_scale	    = dkt_vec3_scale;
constexpr auto vec3_mod        = dkt_vec3_mod;

constexpr auto vec_init        = dkt_vec_init;
constexpr auto vec_init_values = dkt_vec_init_values;
constexpr auto vec_copy        = dkt_vec_copy;
constexpr auto vec_free        = dkt_vec_free;
constexpr auto vec_sum         = dkt_vec_sum;
constexpr auto vec_equals      = dkt_vec_equals;
constexpr auto vec_scale       = dkt_vec_scale;
constexpr auto vec_iszero      = dkt_vec_iszero;
constexpr auto vec_at          = dkt_vec_at;
constexpr auto vec_release     = dkt_vec_release;

constexpr auto mat_free        = dkt_mat_free;
constexpr auto mat_mul         = dkt_mat_mul;
constexpr auto mat_init        = dkt_mat_init;
constexpr auto mat_init_values = dkt_mat_init_values;
constexpr auto mat_at          = dkt_mat_at;
constexpr auto mat_equals      = dkt_mat_equals;
constexpr auto mat_transpose   = dkt_mat_transpose;
constexpr auto mat_sum         = dkt_mat_sum;
constexpr auto mat_iszero      = dkt_mat_iszero;
constexpr auto mat_release     = dkt_mat_release;

constexpr auto vec2_as_mat      = dkt_vec2_to_vec;
constexpr auto vec3_as_mat      = dkt_vec3_to_vec;
constexpr auto vec_as_mat       = dkt_vec_as_mat;
constexpr auto vec2_to_vec     = dkt_vec2_to_vec;
constexpr auto vec3_to_vec     = dkt_vec3_to_vec;
constexpr auto mat_as_vec       = dkt_mat_as_vec;
constexpr auto mat_to_vec2      = dkt_mat_to_vec2;
constexpr auto mat_to_vec3      = dkt_mat_to_vec3;

#else

#define vec2_sum         dkt_vec2_sum
#define vec2_sub         dkt_vec2_sub
#define vec2_neg         dkt_vec2_neg
#define vec2_scale       dkt_vec2_scale
#define vec2_mod         dkt_vec2_mod

#define vec3_sum         dkt_vec3_sum
#define vec3_sub         dkt_vec3_sub
#define vec3_neg         dkt_vec3_neg
#define vec3_scale	    dkt_vec3_scale
#define vec3_mod         dkt_vec3_mod

#define vec_init         dkt_vec_init
#define vec_init_values  dkt_vec_init_values
#define vec_copy         dkt_vec_copy
#define vec_free         dkt_vec_free
#define vec_sum          dkt_vec_sum
#define vec_equals       dkt_vec_equals
#define vec_scale        dkt_vec_scale
#define vec_iszero       dkt_vec_iszero
#define vec_at           dkt_vec_at
#define vec_release      dkt_vec_release

#define mat_free         dkt_mat_free
#define mat_mul          dkt_mat_mul
#define mat_init         dkt_mat_init
#define mat_init_values  dkt_mat_init_values
#define mat_at           dkt_mat_at
#define mat_equals       dkt_mat_equals
#define mat_transpose    dkt_mat_transpose
#define mat_sum          dkt_mat_sum
#define mat_iszero       dkt_mat_iszero
#define mat_release      dkt_mat_release

#define vec2_as_mat       dkt_vec2_to_vec
#define vec3_as_mat       dkt_vec3_to_vec
#define vec_as_mat        dkt_vec_as_mat 
#define vec2_to_vec      dkt_vec2_to_vec
#define vec3_to_vec      dkt_vec3_to_vec
#define mat_as_vec        dkt_mat_as_vec 
#define mat_to_vec2       dkt_mat_to_vec2
#define mat_to_vec3       dkt_mat_to_vec3

#endif
#endif
#endif



/*
 * ################
 * # ENHANCED FOR #
 * ################
 */

#ifndef DEVKIT_NO_FOREACH

// Bypass for DktIterator in generic selection of _dkt_iterator_cast. With this,
// arrays can be converted to iterables and used in foreach loops
inline DktIterator _dkt_dummy_iterator(DktIterator *iter) {
	return *iter;
}

// "Cast" to _dkt_iterator_cast.
// Works with Arrays, Lists, and other structures defined in devkit that have
// a <...>_asiterable function.
// Other structures can be compatible with 'foreach' if an 'iterator'-like function
// is defined for them in the section EXTRA ITERABLES at the start of this header file
#ifndef DEVKIT_MATH
#define _DEVKIT_MATH_ITERABLES
#endif

#ifndef __cplusplus
#define _dkt_iterator_cast(structure) _Generic( (structure), \
		_DEVKIT_ITERABLES \
		_DEVKIT_MATH_ITERABLES \
		DktIterator: _dkt_dummy_iterator, \
		DktString: dkt_str_iterator, \
		DktHeap: dkt_heap_iterator, \
		DktSet: dkt_set_iterator, \
		DktMap: dkt_map_iterator, \
		default: dkt_view_iterator \
		)( &(structure))
#else
#define _dkt_iterator_cast(structure) (structure).iterator()
#endif


#define _DKT_LOCAL_ITER(var_name) _dkt_local_iterator_##var_name


#ifdef __cplusplus
#define _DKT_TYPEOF(expr) decltype(expr)
#else
#define _DKT_TYPEOF(expr) typeof(expr)
#endif

// Foreach macro implementation used for devkit iterables
// Has no side effects
#define dkt_foreach( type, var, iter, ...) {					\
	for ( \
			_DKT_TYPEOF(_dkt_iterator_cast( iter )) _DKT_LOCAL_ITER(var) = _dkt_iterator_cast( iter ); \
			_DKT_LOCAL_ITER(var).ptr < _DKT_LOCAL_ITER(var).end_ptr; \
			_DKT_LOCAL_ITER(var).advance((DktIterator *)&(_DKT_LOCAL_ITER(var)))) \
	{                                              \
		type var = *(_DKT_TYPEOF(var) *) (_DKT_LOCAL_ITER(var).ptr); \
		__VA_ARGS__;										  \
	}															  \
}

// Foreach variant that has side effects. 
// Modifying items in const iterables should be absolutely avoided.
// Const iterables should be iterated with 'dkt_foreach'
#define dkt_foreach_ptr( type, var, iter, ...) {					\
	for ( \
			_DKT_TYPEOF(_dkt_iterator_cast( iter )) _DKT_LOCAL_ITER(var) = _dkt_iterator_cast( iter ); \
			_DKT_LOCAL_ITER(var).ptr < _DKT_LOCAL_ITER(var).end_ptr; \
			_DKT_LOCAL_ITER(var).advance((DktIterator *)&(_DKT_LOCAL_ITER(var)))) \
	{                                              \
		type *var = (type*) (_DKT_LOCAL_ITER(var).ptr); \
		__VA_ARGS__;										  \
	}															  \
}

#ifdef DEVKIT_STRIP_PREFIXES
#define foreach     dkt_foreach
#define foreach_ptr dkt_foreach_ptr
#endif

#endif





/* 
 * ###################
 * # IMPLEMENTATIONS #
 * ###################
 */

/* ITERATOR IMPLEMENTATION */
#ifdef __cplusplus

// Huh?

#endif

/* VIEW IMPLEMENTATION */

#ifdef DEVKIT_VIEW_IMPLEMENTATION

#ifndef DEVKIT_NO_FOREACH
void _dkt_view_advance (DktIterator *it) { 
	it->ptr += ((DktViewIterator*)it)->typesize; 
}

DktViewIterator dkt_view_iterator (const DktViewType *view) {
	DKT_DEBUG (_dkt_view_invariant(view));
	DktView *v = (DktView*) view;
	return (DktViewIterator) { 
		_dkt_view_advance,
		v->items,
		(char*) _dkt_view_end(view),
		v->typesize,
	};
}

const void * _dkt_view_end (const DktViewType *_v) {
	DktView *v = (DktView*) _v;
	return v->items + v->length * v->typesize;
}


#endif

#ifdef __cplusplus // C++ extensions implementation

DktView::DktView (char *items, DktSize typesize, DktSize length) :
	items (items),
	typesize (typesize),
	length (length) {}

auto DktView::operator = (const DktView &v) -> DktView& {
	*this = v;
	return *this;
}

#endif // C++ extensions implementation

void _dkt_view_invariant (const DktViewType *_v) {
	DktView *v = (DktView *) _v;
	// typesize != 0
	DKT_ASSERT(v->typesize, DKT_ERROR_COLLECTION_INVALID_TYPE(v->typesize));
	// length > 0 => items != nullptr
	DKT_ASSERT(!v->length || v->items, DKT_ERROR_VIEW_INV_LENGTH(v->length));
}

void _dkt_view_check_overlap (const DktViewType *_a, const DktViewType *_b) {
	DktView *a = (DktView*)_a,
			  *b = (DktView*)_b;
	const char *a_end, *b_end;
	a_end = a->items + (a->length - 1) * a->typesize;
	b_end = b->items + (b->length - 1) * b->typesize;
	DKT_ASSERT (a_end < b->items || b_end < a->items,
		DKT_ERROR_PTR_OVERLAP (a->items, b->items)
	);
}

DktView _dkt_view_empty (const DktSize type) {
	return (DktView) {
		nullptr,
		type,
		0
	};
}

DktView dkt_view_all (DktViewType *_v) {
	DKT_ASSERT(_v, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_view_invariant(_v));
	DktView *v = (DktView*) _v;
	return *v;
}

DktView dkt_view_of (DktViewType *_v, const DktSize start, const DktSize end) {
	DKT_ASSERT(_v, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_view_invariant(_v));
	DktView *v = (DktView*) _v;
	DKT_ASSERT(end < v->length, DKT_ERROR_OUT_OF_BOUNDS(end, v->length));
	DKT_ASSERT(start < v->length, DKT_ERROR_OUT_OF_BOUNDS(start, v->length));
	DKT_ASSERT(end >= start, DKT_ERROR_SPAN_INVALID(start, end, v->length));
	return (DktView) {
		v->items + start*v->typesize,
		v->typesize,
		end - start,
	};
}

void* dkt_view_at(DktViewType *_v, const DktSize index) {
	DKT_ASSERT(_v, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_view_invariant(_v));
	DktView *v = (DktView*) _v;
	DKT_ASSERT(index < v->length, DKT_ERROR_OUT_OF_BOUNDS(index, v->length));
	return v->items + v->typesize*index;
}

const void * dkt_view_at_const (const DktViewType *_v, const DktSize index) {
	DKT_ASSERT(_v, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_view_invariant(_v));
	DktView *v = (DktView*) _v;
	DKT_ASSERT(index < v->length, DKT_ERROR_OUT_OF_BOUNDS(index, v->length));
	return v->items + v->typesize*index;
}


void dkt_view_set_all( DktViewType *__restrict _v, const void *__restrict value) {
	DKT_ASSERT(_v, DKT_ERROR_NULLPTR);
	DKT_ASSERT(value, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_view_invariant(_v));
	DktView *v = (DktView*) _v;
	for (size_t i = 0; i < v->length; ++i)
		memcpy(v->items + i*v->typesize, value, v->typesize);
}

bool dkt_view_contains(const DktViewType *__restrict _v, const void *__restrict value) {
	DKT_ASSERT(_v, DKT_ERROR_NULLPTR);
	DKT_ASSERT(value, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_view_invariant(_v));
	DktView *v = (DktView*) _v;
	for (size_t i = 0; i < v->length; ++i)
		if (memcmp(v->items + v->typesize*i, value, v->typesize) == 0)
			return true;
	return false;
}

void dkt_view_sort( DktViewType *v, DktComparator func) {
	DKT_ASSERT(v, DKT_ERROR_NULLPTR);
	DKT_ASSERT(func, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_view_invariant(v));
	DktView *view = (DktView*) v;
	qsort( view->items, view->length, view->typesize, func);
}

void dkt_view_replace (DktViewType *dest, const DktViewType *src) {
	DKT_ASSERT(dest, DKT_ERROR_NULLPTR);
	DKT_ASSERT(src , DKT_ERROR_NULLPTR);
	DKT_DEBUG(
		_dkt_view_invariant(dest);
		_dkt_view_invariant(src);
	)
	DktView
		*d = (DktView*) dest,
		*s = (DktView*) src;
	DKT_DEBUG (_dkt_view_check_overlap (dest, src))
	DKT_ASSERT (d->typesize == s->typesize, DKT_ERROR_COLLECTION_DIFF_TYPES(d->typesize, s->typesize));
	DKT_ASSERT (d->length == s->length, DKT_ERROR_SPAN_INVALID(0, s->length, d->length));
	memcpy (d->items, s->items, d->typesize*d->length);
}

void dkt_view_replace_ptr (DktViewType *_dest, const void *__restrict values) {
	DktView *dest = (DktView*) _dest;
	// NOTE: Casting away 'const' from values is acceptable ONLY because 'dkt_view_replace' does
	// not modify the view contents
	DktView values_view = {(char *) values, dest->typesize, dest->length};
	dkt_view_replace (_dest, &values_view);
}

#endif // VIEW IMPLEMENTATION


/* STRING IMPLEMENTATION */

#ifdef DEVKIT_STRING_IMPLEMENTATION

#ifdef __cplusplus // C++ extension

DktStringView::DktStringView () :
	items (nullptr),
	length (0) {}

DktStringView::DktStringView (char *items, const DktSize length) :
	items (items),
	length (length)
{
	DKT_DEBUG(_dkt_str_view_invariant(this));
}

DktStringView::DktStringView (char *text) :
	items (text),
	length (strlen(text)) {}

auto DktStringView::operator [] (const DktSize i) -> char &
{
	return this->items[i];
}
auto DktStringView::operator [] (const DktSize i) const -> const char &
{
	return this->items[i];
}

DktString::DktString () :
	DktStringView (nullptr, 0),
	capacity (0) {}

DktString::DktString(char *items, DktSize length, DktSize capacity) :
	DktStringView (items, length),
	capacity (capacity) 
{
	DKT_DEBUG(_dkt_str_invariant(this));
}

DktString::DktString (const char *text) :
	DktStringView (nullptr, 0),
	capacity (0)
{
	if (text) {
		length = strlen(text);
		items = (char*) calloc (length + 1, 1);
		memcpy (items, text, length);
	}
	capacity = length;
	DKT_DEBUG(_dkt_str_invariant(this));
}

DktString::DktString (const DktStringView &s) : 
	DktStringView (nullptr, s.length),
	capacity (s.length)
{
	if (s.items) items = (char*) calloc (s.length, 1);
	DKT_DEBUG(_dkt_str_invariant(this));
}


#endif // C++ extension

#ifndef DEVKIT_NO_FOREACH
void _dkt_str_advance (DktIterator *it) {
	it->ptr++;
}
DktIterator dkt_str_iterator (const DktStringViewType *_s) {
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_view_invariant(_s));
	DktStringView *s = (DktStringView*) _s;
	return (DktIterator) { 
		_dkt_str_advance,
		s->items,
		dkt_str_at(s, s->length),
	};
}
#endif

void _dkt_str_invariant (const DktString *s) {
	_dkt_str_view_invariant(s);
	if (!s->items) {
		DKT_ASSERT(!s->capacity, DKT_ERROR_STR_INV_CAPACITY_NULLPTR(s->length));
	}
	DKT_ASSERT(s->length <= s->capacity, DKT_ERROR_STR_INV_CAPACITY_LENGTH(s->length, s->capacity));
}
void _dkt_str_view_invariant (const DktStringViewType *_s) {
	DktStringView *s = (DktStringView*)_s;
	DKT_ASSERT(!s->length || s->items, DKT_ERROR_STR_INV_CAPACITY_NULLPTR(s->length));
}

DktString dkt_str_new (const char *text) {
	DKT_ASSERT(text, DKT_ERROR_NULLPTR);
	DktSize length = (DktSize) strlen(text);
	char *items = (char*) calloc(length + 1, sizeof(char));
	memcpy (items, text, length);
	return (DktString) { items, length, length };
}

DktString dkt_str_buffer (const DktSize init_size) {
	return (DktString) {
		init_size ? (char*) calloc(init_size, sizeof(char)) : nullptr,
		0,
		init_size,
	};
}


void dkt_str_init ( DktString *s, const char *text) {
	DKT_ASSERT(s, DKT_ERROR_NULLPTR);
	DKT_ASSERT(text, DKT_ERROR_NULLPTR);
	DktSize slen = strlen(text);
	memcpy( (void*)&s->length, &slen, sizeof(s->length));
	memcpy( s->items, text, s->length);
}


DktStringView dkt_str_view_all (const DktStringViewType *_s) {
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_view_invariant(_s));
	DktStringView *s = (DktStringView*)_s;
	return (DktStringView) {
		s->items,
		s->length,
	};
}

DktStringView dkt_str_view (const DktStringViewType *_s, const DktSize start, const DktSize end) {
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_view_invariant(_s));
	DktStringView *s = (DktStringView*)_s;

	DKT_ASSERT(end < s->length, DKT_ERROR_OUT_OF_BOUNDS(end, s->length));
	DKT_ASSERT(start < s->length, DKT_ERROR_OUT_OF_BOUNDS(start, s->length));
	DKT_ASSERT(end > start, DKT_ERROR_SPAN_INVALID(start, end, s->length));

	return (DktStringView) {
		s->items + start,
		end - start,
	};
}

char* dkt_str_at (DktStringViewType *_s, const DktSize index) {
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_view_invariant(_s));
	DktStringView *s = (DktStringView*)_s;
	return s->items + index;
}

const char* dkt_str_at_const (const DktStringViewType *_s, const DktSize index) {
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_view_invariant(_s));
	DktStringView *s = (DktStringView*)_s;
	return s->items + index;
}


void dkt_str_reverse (DktStringViewType *_s) {
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_view_invariant(_s));
	DktStringView *s = (DktStringView*)_s;

	DktSize temp = 0;
	for (DktSize i = 0; i < s->length; ++i) {
		temp = s->items[i];
		s->items[i] = s->items[s->length - 1 - i];
		s->items[s->length - 1 - i] = temp;
	}
}

const char* dkt_str_cstr(const DktStringViewType *_s) {
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_view_invariant(_s));
	const DktStringView *s = (DktStringView*)_s;
	return s->items;
}

int dkt_str_cmp(const DktStringViewType *_a, const DktStringViewType *_b) {
	DKT_ASSERT(_a, DKT_ERROR_NULLPTR);
	DKT_ASSERT(_b, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_view_invariant(_a));
	DKT_DEBUG(_dkt_str_view_invariant(_b));
	DktStringView *a = (DktStringView*)_a;
	DktStringView *b = (DktStringView*)_b;

	// Take minimum length
	DktSize min_length = (a->length <= b->length)
		? a->length
		: b->length;

	for (DktSize i = 0; i < min_length; ++i) {
		if (a->items[i] == b->items[i]) continue;
		return memcmp(a->items + i, b->items + i, sizeof(char));
	}

	return memcmp(&a->length, &b->length, sizeof(DktSize));
}

void dkt_str_clear (DktString *s) {
	DKT_ASSERT(s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_invariant(s));
	memset (s->items, 0, s->capacity * sizeof(char));
	s->length = 0;
}

DktString dkt_str_release (DktString *s) {
	DKT_ASSERT(s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_invariant(s));
	char *cstr = s->items;
	DktSize len = s->length,
			  cap = s->capacity;
	memset ((void*)s, 0, sizeof(*s));
	return (DktString) { cstr, len, cap };
}


DktString dkt_str_copy(const DktString *s) {
	DKT_ASSERT(s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_invariant(s));
	char *copy = (char*) calloc(s->capacity, sizeof(char));
	return (DktString) {
		copy,
		s->length,
		s->capacity,
	};
}

void dkt_str_put (DktString *sb, const char c) {
	DKT_ASSERT(sb, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_invariant(sb));

	dkt_str_reserve (sb, sb->length + 1);
	sb->items[sb->length++] = c;
}

void dkt_str_append( DktString *sb, const DktStringViewType *_s) {
	DKT_ASSERT(sb, DKT_ERROR_NULLPTR);
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_invariant(sb));
	DKT_DEBUG(_dkt_str_view_invariant(_s));
	const DktStringView *s = (const DktStringView*)_s;
	DKT_DEBUG (
		DktView a = { sb->items, 1, sb->capacity };
		DktView b = { s->items, 1, s->length };
		_dkt_view_check_overlap (&a, &b);
	)

	DktSize new_size = sb->length + s->length;

	if ( new_size > sb->capacity) {
		DktSize new_cap = sb->capacity + 1;
		do {
			new_cap *= 2;
		} while (new_cap < new_size);
		dkt_str_reserve( sb, new_cap);
	}

	strcat(sb->items, s->items);
	sb->length = new_size;
}

void dkt_str_cappend( DktString *sb, const char *s) {
	DKT_ASSERT(sb, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_invariant(sb));
	DKT_ASSERT(s, DKT_ERROR_NULLPTR);
	DktStringView wrap = { (char*)s, (DktSize) strlen(s) };
	dkt_str_append(sb, &wrap);
}


void dkt_str_reserve (DktString *sb, DktSize n) {
	DKT_ASSERT(sb, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_str_invariant(sb));
	if (sb->capacity >= n) return;

	DktSize cap = sb->capacity ? sb->capacity : DKT_LIST_MIN_CAPACITY;
	while (cap < n) {
		cap *= 2;
	}
	sb->items = sb->items
		? (char*) realloc (sb->items, sizeof(char)*cap)
		: (char*) calloc (cap, sizeof(char));
	sb->capacity = cap;
}

void dkt_str_free(const DktString *sb) {
	DKT_ASSERT(sb, DKT_ERROR_NULLPTR);
	if (sb->items) free((void*)sb->items);
	memset((void*)sb, 0, sizeof(*sb));
}


#endif // STRING IMPLEMENTATION

/* STACK IMPLEMENTATION */

#ifdef DEVKIT_STACK_IMPLEMENTATION

#ifdef __cplusplus // C++ extension

DktStack::DktStack (char *items, DktSize typesize, DktSize length, DktSize capacity) :
	DktView (items, typesize, length),
	capacity (capacity) { }


DktStack::DktStack (const DktView &v) :
	DktView (
		v.items ? (char*) calloc (v.length, v.typesize) : nullptr,
		v.typesize,
		v.length
	),
	capacity (v.length)
{
	if (this->items) std::memcpy (this->items, v.items, v.length * v.typesize);
}

#endif // C++ extension

void _dkt_stack_invariant (const DktStackType *_s) {
	_dkt_view_invariant(_s);
	const DktStack *s = (DktStack*)_s;
	// (capacity > 0) <=> (items != nullptr)
	DKT_ASSERT((s->capacity && s->items) || (!s->capacity && !s->items), 
		DKT_ERROR_STACK_INV_CAPACITY_NULLPTR(s->capacity));
	// length <= capacity
	DKT_ASSERT(s->length <= s->capacity, 
		DKT_ERROR_STACK_INV_CAPACITY_LENGTH(s->length, s->capacity));
}

DktStack _dkt_stack_new (const DktSize typesize, const DktSize capacity) {
	return (DktStack) {
		capacity ? (char*) calloc(capacity, typesize) : nullptr,
		typesize,
		0,
		capacity,
	};
}

DktStack dkt_stack_from_view (const DktViewType *_v) {
	DKT_ASSERT(_v, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_view_invariant(_v));
	DktView *v = (DktView*)_v;

	char *items = v->length ? (char*) calloc(v->length, v->typesize) : nullptr;
	return (DktStack) { items, v->typesize, v->length, v->length }; 
}

DktStack dkt_stack_copy (DktStackType *_s) {
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_stack_invariant(_s));
	DktStack *s = (DktStack *)_s;

	char *items = s->items ? (char*) calloc(s->capacity, s->typesize) : nullptr;

	memcpy (items, s->items, s->length * s->typesize);
	return (DktStack) {
		items,
		s->typesize,
		s->length,
		s->capacity
	};
}

void _dkt_stack_init (DktStackType *_s, const DktSize typesize, const DktSize capacity) {
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DktStack *s = (DktStack*)_s;
	DKT_ASSERT (!s->items && !s->typesize && !s->length && !s->capacity,
			DKT_ERROR_STACK_INITIALIZED);
	s->items = capacity ? (char*) calloc(capacity, typesize) : nullptr;
	s->typesize = typesize;
	s->length = 0;
	s->capacity = capacity;
	_dkt_stack_invariant(s);
}

void dkt_stack_reserve (DktStackType *_s, DktSize n) {
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_stack_invariant(_s));
	DktStack *s = (DktStack*)_s;

	if (s->capacity < n) {
        if (!s->capacity) s->capacity++;
		do {
			s->capacity *= 2;
		} while (s->capacity < n);

		s->items = (char*) (s->items 
			? realloc (s->items, s->capacity * s->typesize)
			: calloc (s->capacity, s->typesize));
	}
}

void dkt_stack_push (DktStackType *_s, const void *__restrict value) {
	DKT_ASSERT(value, DKT_ERROR_NULLPTR)
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR)
	DKT_DEBUG(_dkt_stack_invariant(_s))
	DktStack *s = (DktStack*)_s;
	DKT_DEBUG (
		DktView view_value = { (char*) value, s->typesize, 1 };
		_dkt_view_check_overlap(s, &view_value);
	)
	
	dkt_stack_reserve(s, s->length + 1);
	char *add = s->items + s->length++ * s->typesize;
	memcpy (add, value, s->typesize);
}

void dkt_stack_push_n (DktStackType *__restrict _s, DktSize n, const void *__restrict values) {
	DKT_ASSERT(values, DKT_ERROR_NULLPTR);
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_stack_invariant(_s));
	DktStack *s = (DktStack*)_s;
	DKT_DEBUG (
		DktView view_values = { (char*) values, s->typesize, n };
		_dkt_view_check_overlap(s, &view_values);
	)

	dkt_stack_reserve(s, s->length + n);
	char *add = s->items + s->length * s->typesize;
	memcpy (add, values, n * s->typesize);
	s->length += n;
}

void dkt_stack_concat (DktStackType *_s, const DktViewType *_v) {
	DKT_ASSERT(_v, DKT_ERROR_NULLPTR);
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_stack_invariant(_s));
	DKT_DEBUG(_dkt_view_invariant(_v));
	DktStack *s = (DktStack*)_s;
	DktView *v = (DktView*)_v;
	DKT_ASSERT(s->typesize == v->typesize, 
			DKT_ERROR_COLLECTION_DIFF_TYPES(s->typesize, v->typesize));
	DKT_DEBUG (_dkt_view_check_overlap (_s, _v));

	dkt_stack_reserve(s, s->length + v->length);
	char *add = s->items + s->length * s->typesize;
	memcpy (add, v->items, v->length * s->typesize);
	s->length += v->length;
}

void dkt_stack_pop (DktStackType *_s, void *__restrict dest) {
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_stack_invariant(_s));
	DktStack *s = (DktStack*)_s;
	DKT_DEBUG (
		DktView view_dest = { dest, s->typesize, 1 };
		_dkt_view_check_overlap (_s, &view_dest);
	)

	if (dest) {
		char *r = s->items + s->length * s->typesize;
		memcpy (dest, r, s->typesize);
	}
	s->length--;
}

void * dkt_stack_top  (DktStackType *_s) {
	return dkt_view_at (_s, ((DktView*)_s)->length - 1);
}

const void * dkt_stack_top_const  (const DktStackType *_s) {
	return dkt_view_at_const (_s, ((DktView*)_s)->length - 1);
}

void dkt_stack_trim (DktStackType *_s) {
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_stack_invariant(_s));
	DktStack *s = (DktStack*)_s;

	s->capacity = s->length;
}

void dkt_stack_clear (DktStackType *_s) {
	((DktStack *)_s)->length = 0;
}

void dkt_stack_free (DktStackType *_s) {
	DKT_ASSERT(_s, DKT_ERROR_NULLPTR);
	DktStack *s = (DktStack*)_s;

	if (s->items) free(s->items);
}

DktView dkt_stack_view (DktStack *s) {
	return (DktView) {
		s->items,
		s->typesize,
		s->length
	};
}

DktStack dkt_stack_release (DktStack *s) {
	DKT_ASSERT(s, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_stack_invariant(s));

	char *items = s->items;
	DktSize typesize = s->typesize,
			  length = s->length,
			  capacity = s->capacity;

	if (s->items) free(s->items);
	memset ((void*) s, 0, sizeof(*s));
	return (DktStack) { items, typesize, length, capacity };
}

#endif // STACK IMPLEMENTATION

/* LIST IMPLEMENTATION */

#ifdef DEVKIT_LIST_IMPLEMENTATION

#ifdef __cplusplus // C++ extension


DktList::DktList (char *items, size_t typesize, DktSize length, DktSize capacity) :
	DktStack (items, typesize, length, capacity) { }


DktList::DktList (const DktView &v) :
	DktStack (
		v.length ? (char*) calloc(v.length, v.typesize) : nullptr,
		v.typesize,
		v.length,
		v.length
	)
{
	if (items) memcpy (items, v.items, v.length * v.typesize);
}


#endif // C++ extension

void _dkt_list_invariant (const DktList *l) {
	_dkt_stack_invariant(l);
}

DktList _dkt_list_new(DktSize typesize, DktSize capacity) {
	return (DktList) {
		capacity ? (char*) calloc(capacity, typesize) : nullptr,
		typesize,
		0,
		capacity,
	};
}

void _dkt_list_init (DktList *l, const DktSize typesize, const DktSize capacity) {
	DKT_ASSERT(l, DKT_ERROR_NULLPTR);
	DKT_ASSERT(!l->items && !l->length && !l->typesize && !l->capacity,
			DKT_ERROR_LIST_INITIALIZED);

	l->typesize = typesize;
	l->capacity = capacity >= DKT_LIST_MIN_CAPACITY ? capacity : DKT_LIST_MIN_CAPACITY;
	l->items = capacity ? (char*) calloc(l->capacity, typesize) : nullptr;
	DKT_DEBUG(_dkt_list_invariant(l));
}

DktList dkt_list_from_view (const DktViewType *v) {
	DKT_ASSERT(v, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_view_invariant(v));
	DktView *l = (DktView*) v;
	char *items = (char*) calloc( l->length, l->typesize);
	memcpy( items, l->items, l->length*l->typesize);
	return (DktList) {
		items,
		l->typesize,
		l->length,
		l->length,
	};
}

DktList dkt_list_copy (const DktList *l) {
	DKT_ASSERT(l, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_list_invariant(l));
	DktList cpy = { 
		(char*) calloc (l->capacity, l->typesize),
		l->typesize, 
		l->length, 
		l->capacity 
	};
	memcpy (cpy.items, l->items, l->length * l->typesize);
	return cpy;
}

void dkt_list_free( const DktList *list) {
	DKT_ASSERT(list, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_list_invariant(list));
	if (list->items) {
		free( list->items);
		*(char**)&list->items = nullptr;
	}
	*(DktSize*)&list->length = 0;
}

void * dkt_list_at   (DktList *l, DktSize i) {
	return dkt_view_at (l, i);
}
void * dkt_list_back (DktList *l) {
	return dkt_stack_top (l);
}
const void * dkt_list_at_const   (const DktList *l, DktSize i) {
	return dkt_view_at_const (l, i);
}
const void * dkt_list_back_const (const DktList *l) {
	return dkt_stack_top_const (l);
}


inline void dkt_list_push_n (DktList *list, const DktSize nitems, const void *__restrict values) {
	dkt_stack_push_n(list, nitems, values);
}

inline void dkt_list_push (DktList *l, const void *__restrict value) {
	dkt_stack_push(l, value);
}


void dkt_list_insert_n (DktList *l, DktSize index, DktSize n, const void *__restrict values) {
	DKT_ASSERT(l, DKT_ERROR_NULLPTR);
	DKT_ASSERT(values, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_list_invariant(l));
	DKT_ASSERT(index < l->length, DKT_ERROR_OUT_OF_BOUNDS(index, l->length));
	DKT_DEBUG (
		DktView view_values = { (char*) values, l->typesize, n };
		_dkt_view_check_overlap (l, &view_values);
	)

	if (index == l->length) {
		dkt_stack_push_n (l, n, values);
		return;
	}

	dkt_stack_reserve (l, l->length + n);
	const DktSize bytes = n * l->typesize;
	char *insertion = l->items + index * l->typesize;
	char *move = insertion + bytes;
	memmove (move, insertion, bytes);
	memcpy (insertion, values, bytes);
	l->length += n;
}


void dkt_list_remove( void *dest, DktList *list, const DktSize index) {
	DKT_ASSERT(list, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_list_invariant(list));
	DKT_ASSERT(index <= list->length, DKT_ERROR_OUT_OF_BOUNDS(index, list->length));

	if (dest) memcpy( dest, list->items + index, list->typesize);

	// If the item isn't last, every following item must be shifted backwards.
	if (index != --list->length) {
		char *_dest = list->items + index*list->typesize;
		char *src = _dest + list->typesize; // list->items + (index+1)*list->typesize
		memmove( _dest, src, list->typesize * (list->length - 1 - index) );
	}
}

void dkt_list_pop (void *const dest, DktList *l) {
	DKT_ASSERT(l, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_list_invariant(l));
	dkt_list_remove (dest, l, l->length - 1);
}


int _devkit_list_cmp(const void *a, const void*b) {
	return memcmp(a,b, sizeof(DktSize));
}

void dkt_list_remove_n ( 
		void *__restrict dest, 
		DktList *l, 
		const DktSize nitems, 
		const DktSize *__restrict indices) 
{
	if (!nitems) return;

	DKT_ASSERT(l, DKT_ERROR_NULLPTR);
	DKT_ASSERT(indices, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_list_invariant(l));
	DKT_DEBUG (
		DktView view_indices = { (char*) indices, sizeof(*indices), nitems };
		DktView view_dest = { (char*) dest, l->typesize, 1 };
		_dkt_view_check_overlap (l, &view_indices);
		_dkt_view_check_overlap (l, &view_dest);
		_dkt_view_check_overlap (&view_dest, &view_indices);
	)

#if defined(DEVKIT_INTERFACING) || defined(__cplusplus)
	DktSize *sorted = (DktSize*) alloca(nitems * sizeof(DktSize));
#else
	DktSize sorted[nitems];
#endif
	memcpy (sorted, indices, sizeof(DktSize)*nitems);
	qsort (sorted, nitems, sizeof(DktSize), _devkit_list_cmp);

	for (DktSize item = 0; item < nitems; item++) {
		DktSize index = indices[item] - item;
		if (dest) memcpy( (char*)dest + item*l->typesize, l->items + index*l->typesize, l->typesize);
		
		// If the item isn't last, every following item must be shifted backwards.
		if (index != --l->length) {
			void *_dest = l->items + index*l->typesize, 
				 *src = l->items + (index+1)*l->typesize;
			memmove( _dest, src, l->typesize * (l->length - index));
		}
	}
}

inline void dkt_list_clear (DktList *l) {
	dkt_stack_clear(l);
}

inline void dkt_list_concat(DktList *__restrict l, const DktViewType *__restrict v) {
	dkt_stack_concat (l, v);
}


inline void dkt_list_reserve (DktList *l, DktSize n) {
	dkt_stack_reserve (l, n);
}

inline void dkt_list_trim( DktList *l) {
	dkt_stack_trim(l);
}

DktList dkt_list_release (DktList *l) {
	DKT_ASSERT(l, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_list_invariant(l));

	char *items = l->items;
	DktSize length = l->length;
	DktSize capacity = l->capacity;
	l->items = nullptr;
	l->length = 0;
	l->capacity = 0;
	return (DktList) { items, l->typesize, length, capacity };
}

#endif // LIST IMPLEMENTATION




/* ARRAY IMPLEMENTATION */

#ifdef DEVKIT_ARRAY_IMPLEMENTATION

#ifdef __cplusplus // C++ extension
						 //
DktArray::DktArray () : 
	DktView (nullptr, 0, 0) {}

DktArray::DktArray (char *items, size_t typesize, DktSize length) :
		DktView (items, typesize, length) 
{
	DKT_DEBUG(_dkt_view_invariant(this));
}

DktArray::DktArray (const DktView &v) :
	DktView (
		v.items ? (char*) calloc (v.length, v.typesize) : nullptr,
		v.typesize,
		v.length
	) 
{
	DKT_DEBUG(_dkt_view_invariant(this));
	if (items) memcpy (items, v.items, v.length * v.typesize);
}


#endif // C++ extension

DktArray _dkt_arr_new( const DktSize typesize, const DktSize length) {
	DKT_ASSERT(typesize, DKT_ERROR_COLLECTION_INVALID_TYPE(typesize));
	char *items = nullptr;
	if (length) {
		items = (char*) calloc(length, typesize);
	}
	return (DktArray) { items, typesize, length };
}

DktView dkt_arr_view (DktArray *a) {
	DKT_DEBUG(_dkt_view_invariant(a));
	return (DktView) { a->items, a->typesize, a->length };
}

DktArray dkt_arr_from_view(const DktViewType *_v) {
	DKT_ASSERT(_v, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_view_invariant(_v));
	DktView *v = (DktView*) _v;

	char *items = nullptr;
	if (v->items) {
		items = (char*) calloc( v->length, v->typesize);
		memcpy( items, v->items, v->typesize*v->length);
	}
	return (DktArray) { items, v->typesize, v->length };
}

DktArray dkt_arr_copy (const DktArray *a) {
	DktArray copy = _dkt_arr_new(a->typesize, a->length);
	memcpy (copy.items, a->items, a->typesize * a->length);
	return copy;
}

void dkt_arr_init_values ( DktArray *a, const void *const values) {
	DKT_ASSERT(values, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_view_invariant(a));
	if (a->items) memcpy(a->items, values, a->typesize*a->length);
}

inline void *dkt_arr_at (DktArray *a, const DktSize index) {
	return dkt_view_at (a, index);
}

const void * dkt_arr_at_const (const DktArray *a, const DktSize index) {
	DKT_DEBUG(_dkt_view_invariant(a));
	return a->items + index * a->typesize;
}


void _dkt_arr_init( DktArray *a, const DktSize typesize, const DktSize length) {
	DKT_ASSERT(a, DKT_ERROR_NULLPTR);
	DKT_ASSERT(!a->items && !a->typesize && !a->length,
		DKT_ERROR_ARR_INITIALIZED);
	DKT_ASSERT(typesize, DKT_ERROR_COLLECTION_INVALID_TYPE(typesize));
	if (length) a->items = (char*) calloc(length, typesize);
	*(DktSize*)&a->typesize = typesize;
	a->length = length;
}


DktArray dkt_arr_concat (const DktArray *a, const DktViewType *_b) {
	const DktView *b = (DktView *) _b;
	DKT_ASSERT(b, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_view_invariant(a));
	DKT_DEBUG(_dkt_view_invariant(b));
	DKT_ASSERT(a->typesize == b->typesize, 
			DKT_ERROR_COLLECTION_DIFF_TYPES(a->typesize, b->typesize));

	DktSize newlen = a->length + b->length;

	char *concat = (char*) calloc( newlen, a->typesize);
	memcpy( concat, a->items, a->length*a->typesize);
	memcpy( concat + a->length*a->typesize, b->items, b->length*a->typesize);

	return (DktArray) { concat, a->typesize, newlen };
}

DktArray dkt_arr_release (DktArray *a) {
	DKT_DEBUG(_dkt_view_invariant(a));
	char *items = a->items;
	size_t typesize = a->typesize;
	DktSize length = a->length;
	memset ((void*) a, 0, sizeof(*a));
	return (DktArray) { items, typesize, length };
}

void dkt_arr_free(const DktArray *a) {
	DKT_DEBUG(_dkt_view_invariant(a));
	if (a->items) {
		free(a->items);
		*(char**)&a->items = nullptr;
	}
	*(DktSize*)&a->length = 0;
}

#endif // ARRAY IMPLEMENTATION


/* POINTERS IMPLEMENTATION */

#if defined(DEVKIT_POINTERS_IMPLEMENTATION) //&& !defined(DEVKIT_INTERFACING)

#ifndef DEVKIT_INTERFACING

/* Creates an iterable object associated with the 'array' of 'length' items of 'typesize' */
DktViewIterator _dkt_iterator (void* a, DktSize length, DktSize typesize) {
	DKT_ASSERT(a, DKT_ERROR_NULLPTR);
	return (DktViewIterator) {
		_dkt_view_advance,
		(char*) a,
		(char*) a + length*typesize,
		typesize,
	};
}

#endif

/* Gives a set of numbers from 'start' to 'end' - 1 */
void* _dkt_range( long start, long end, bool islong) {
	DKT_DEBUG(
	DKT_ASSERT(start != end, DKT_ERROR_RANGE_INVALID(start, end));
	)
	int sign = (start < end) ? 1 : -1;
	long delta = labs(end - start);
	if (islong) {
		long *dest = (long*) calloc( delta, sizeof(long));
		for (long l = 0; l != delta; l++, start += sign) {
			dest[l] = start;
		}
		return dest;
	}
	else {
		int *dest = (int*) calloc( delta, sizeof(int));
		for (long l = 0; l != delta; l++, start += sign) {
			dest[l] = (int) start;
		}
		return dest;
	}
}


/* Returns a uniform dkt_range of 'steps' values between 'start' and 'end'.
 * NOTE: steps must be larger or equal than 2 */
void* _dkt_linspace( double start, double end, size_t steps, bool isfloat) {
#ifdef DEVKIT_DEBUG
	DKT_ASSERT(start != end, DKT_ERROR_LINSPACE_INVALID(start, end));
	DKT_ASSERT(steps >= 2, DKT_ERROR_LINSPACE_STEPS(steps));
#endif

	if (isfloat) {
		float delta = (end - start) / (steps - 1);
		float *values = (float*) calloc( steps, sizeof(float));
		for ( size_t step = 0; step < steps; step++) values[step] = start + delta*step;
		return values;
	}
	else {
		double delta = (end - start) / (steps - 1);
		double *values = (double*) calloc( steps, sizeof(double));
		for ( size_t step = 0; step < steps; step++) values[step] = start + delta*step;
		return values;
	}
}


void _dkt_free_all( void **ptrs) {
	DKT_DEBUG(
		DKT_ASSERT(ptrs, DKT_ERROR_NULLPTR);
	)
	for (int i = 0; ptrs[i]; ++i) {
		DKT_DEBUG(
			DKT_ASSERT(ptrs[i], DKT_ERROR_NULLPTR);
		)
		free(ptrs[i]);
	}
}

#endif // POINTER IMPLEMENTATION


/*
 * HEAP IMPLEMENTATION
 */

#ifdef DEVKIT_HEAP_IMPLEMENTATION

#ifdef __cplusplus // C++ extension

DktHeap::DktHeap (char *items, DktSize typesize, DktSize length, DktSize capacity, DktComparator cmp) :
	items (items), 
	typesize (typesize), 
	length (length), 
	capacity (capacity),
	cmp (cmp) 
{
	DKT_DEBUG(_dkt_heap_invariant(this));
}

DktHeap::DktHeap (DktComparator cmp) :
	items (nullptr),
	typesize (0),
	length (0),
	capacity (0),
	cmp (cmp) {}

#endif // C++ extension

#define DKT_HEAP_IDX(inner_list, idx) ((inner_list)->items + idx*((inner_list)->typesize))

inline DktSize _dkt_heap_parent(DktSize i) {
	return (i) ? (i-1)/2 : 0;
}

inline DktSize _dkt_heap_cleft(DktSize i) {
	return 2*i + 1;
}
inline DktSize _dkt_heap_cright(DktSize i) {
	return 2*i + 2;
}

void _dkt_heap_invariant (const DktHeap *h) {
	_dkt_list_invariant((DktList*) h);
	DKT_ASSERT(h->cmp, DKT_ERROR_HEAP_INV_COMPARATOR_NULLPTR);
}

DktHeap _dkt_heap_new(const DktSize typesize, DktComparator cmp) {
	DKT_ASSERT(typesize, DKT_ERROR_COLLECTION_INVALID_TYPE(typesize));
	DKT_ASSERT(cmp, DKT_ERROR_NULLPTR);
	DktList super = _dkt_list_new(typesize, 0);
	return (DktHeap) {
		super.items,
		super.typesize,
		super.length,
		dkt_list_release(&super).capacity,
		cmp
	};
}

void _dkt_heap_init(DktHeap *heap, const DktSize typesize, DktComparator cmp) {
	DKT_ASSERT(cmp, DKT_ERROR_NULLPTR);
	DKT_ASSERT(heap, DKT_ERROR_NULLPTR);
	DKT_ASSERT(!heap->items && !heap->length && !heap->typesize && !heap->capacity,
			DKT_ERROR_HEAP_INITIALIZED);
	heap->typesize = typesize;
	heap->cmp = cmp;
	DKT_DEBUG(_dkt_heap_invariant(heap));
}


void _dkt_heap_move_up(DktHeap *heap, DktSize i) {
	// Return if i is 0 (front)
	if (!i) return;

	DktList *as_list = (DktList*) heap;
	DktComparator cmp = heap->cmp;

	DktSize par_i = _dkt_heap_parent(i);
	// Buffer for swapping
#ifdef __cplusplus
	char *tmp = (char*) alloca(as_list->typesize);
#else
	char tmp[as_list->typesize];
#endif

	while (par_i != i && cmp(DKT_HEAP_IDX(as_list, par_i), DKT_HEAP_IDX(as_list, i)) > 0) {
		// Swap
		//printf("Items :: i = %d, par_i = %d\n", unref(int, DKT_HEAP_IDX(as_list, par_i)), unref(int, DKT_HEAP_IDX(as_list, i)));
		//printf("Stuff :: %u, %u\n", i, par_i);
		memcpy(tmp, DKT_HEAP_IDX(as_list, i), as_list->typesize);
		memcpy(DKT_HEAP_IDX(as_list, i), DKT_HEAP_IDX(as_list, par_i), as_list->typesize);
		memcpy(DKT_HEAP_IDX(as_list, par_i), tmp, as_list->typesize);

		i		= par_i;
		par_i	= _dkt_heap_parent(par_i);
	}
}

void _dkt_heap_move_down(DktHeap *heap, DktSize i) {
	DktList *as_list = (DktList*) heap;
	DktComparator cmp = heap->cmp;
	DktSize cx = 0;
	{
		DktSize cleft	= _dkt_heap_cleft(i);
		DktSize cright = _dkt_heap_cright(i);

		if (cleft >= as_list->length) {
			if (cright >= as_list->length)
				return;
			cx = cright;
		}
		else if (cright >= as_list->length) {
			cx = cleft;
		}
		else {
			cx = (cmp(DKT_HEAP_IDX(as_list, cleft), DKT_HEAP_IDX(as_list, cright)) <= 0) 
				? cleft 
				: cright;
		}
	}

	if (cmp(DKT_HEAP_IDX(as_list, i), DKT_HEAP_IDX(as_list, cx)) > 0) {
		{
			// Swap
		#ifdef __cplusplus
			char *tmp = (char*) alloca(as_list->typesize);
		#else
			char tmp[as_list->typesize];
		#endif
			memcpy(tmp, DKT_HEAP_IDX(as_list, i), as_list->typesize);
			memcpy(DKT_HEAP_IDX(as_list, i), DKT_HEAP_IDX(as_list, cx), as_list->typesize);
			memcpy(DKT_HEAP_IDX(as_list, cx), tmp, as_list->typesize);
		}
		_dkt_heap_move_down(heap, cx);
	}
}


void dkt_heap_push(DktHeap *__restrict heap, const void *__restrict value) {
	DKT_ASSERT(value, DKT_ERROR_NULLPTR);
	DKT_ASSERT(heap, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_heap_invariant(heap));
	dkt_list_push((DktList*) heap, value);
	_dkt_heap_move_up(heap, heap->length - 1);
}


const void* dkt_heap_front(const DktHeap *heap) {
	DKT_ASSERT(heap, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_heap_invariant(heap));
	return heap->items;
}


void dkt_heap_pop_front(DktHeap *__restrict heap, void *__restrict dest) {
	DKT_ASSERT(heap, DKT_ERROR_NULLPTR);
	DKT_ASSERT(dest, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_heap_invariant(heap));
	DktList *as_list = (DktList*) heap;
	if (!as_list->length) return;

	// Take out front (if dest) and put the last element at the front, then move down
	if (dest) memcpy(dest, DKT_HEAP_IDX(as_list, 0), as_list->typesize);

	--as_list->length;
	if (as_list->length > 0) {
		memcpy(DKT_HEAP_IDX(as_list, 0), DKT_HEAP_IDX(as_list, as_list->length), as_list->typesize);
		memset(DKT_HEAP_IDX(as_list, as_list->length), 0, as_list->typesize);
		_dkt_heap_move_down(heap, 0);
	}
	else {
		memset(DKT_HEAP_IDX(as_list, 0), 0, as_list->typesize);
	}
}


void dkt_heap_clear (DktHeap *heap) {
	DKT_ASSERT(heap, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_heap_invariant(heap));

	memset (heap->items, 0, heap->capacity * heap->typesize);
}

void dkt_heap_free (DktHeap *heap) {
	DKT_ASSERT(heap, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_heap_invariant(heap));
	dkt_list_free((const DktList*) heap);
	memset ((void*)&heap->cmp, 0, sizeof(heap->cmp));
}


void dkt_heap_trim(DktHeap *heap) {
	DKT_ASSERT(heap, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_heap_invariant(heap));
	dkt_list_trim((DktList*) heap);
}

DktHeap dkt_heap_release (DktHeap *heap) {
	DKT_ASSERT(heap, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_heap_invariant(heap));
	DktComparator cmp = heap->cmp;
	heap->cmp = 0;
	return (DktHeap) { 
		heap->items,
		heap->typesize,
		heap->length,
		dkt_list_release((DktList*) heap).capacity, 
		cmp 
	};
}

#ifndef DEVKIT_NO_FOREACH
DktHeapIterator dkt_heap_iterator (DktHeap *h) {
	DKT_ASSERT(h, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_heap_invariant(h));
	return (DktHeapIterator) {
		_dkt_view_advance,
		h->items,
		h->items + h->length*h->typesize,
		h->typesize,
	};
}
#endif

#undef DKT_HEAP_IDX

#endif // HEAP IMPLEMENTATION





/* SET IMPLEMENTATION */

#ifdef DEVKIT_SET_IMPLEMENTATION

#define DKT_SET_INIT_BUCKETS 8
#define DKT_SET_BUCKET_CAPACITY 3

#define DKT_SET_BUCKET_SIZE(type_size) ( sizeof(struct _dkt_set_bucket) + DKT_SET_BUCKET_CAPACITY*(type_size) )
#define DKT_SET_BUCKET_OFFSET(i, set) ((i) * (sizeof(*(set).items) + DKT_SET_BUCKET_CAPACITY*(set).typesize))
#define DKT_SET_BUCKET(i, set) ((struct _dkt_set_bucket*)( ((char*)(set).items) + DKT_SET_BUCKET_OFFSET((i), (set)) ))


#ifndef DEVKIT_NO_FOREACH

#define _DKT_BUCKET(set_buckets, set_ts, idx) ((struct _dkt_set_bucket*) \
		( (char*)((set_buckets) + (idx)) + ((idx) * (DKT_SET_BUCKET_CAPACITY)*(set_ts) ) ))

void _dkt_set_advance (DktIterator *_it) {
	DktSetIterator *it = (DktSetIterator *) _it;
	
	if (it->ptr - (char*)(it->bucket + 1) == (it->bucket->length - 1)*it->typesize) {
		struct _dkt_set_bucket *next_bucket;

		do {
			next_bucket = _DKT_BUCKET(it->bucket, it->typesize, 1);
			it->bucket = next_bucket;
			it->ptr = (char*)(it->bucket + 1);
		} while (it->ptr != it->end_ptr && !it->bucket->length);
	}
	else {
		it->ptr += it->typesize;
	}
}

DktSetIterator dkt_set_iterator (const DktSet *s) {
	struct _dkt_set_bucket 
		*start = s->items,
		*end = DKT_SET_BUCKET(s->nbuckets, *s);
	
	for (DktSize i = 1; !start->length && start != end; ++i) {
		start = DKT_SET_BUCKET(i, *s);
	}

	return (DktSetIterator) {
		_dkt_set_advance,
		(char*) (start + 1),
		(char*) (end + 1),
		start,
		s->typesize,
	};
}

#endif

#ifdef __cplusplus // C++ extension

DktSet::DktSet () :
	items (nullptr),
	nbuckets (0),
	typesize (0),
	hash (nullptr) {}

DktSet::DktSet (_dkt_set_bucket *items, DktHash hash, DktSize nbuckets, DktSize typesize) :
	items (items),
	nbuckets (nbuckets),
	typesize (typesize),
	hash (hash ? hash : DKT_DEFAULT_HASH) 
{
	DKT_DEBUG(_dkt_set_invariant(this));
}


#endif // C++ extension


DktSet _dkt_set_new (DktSize typesize, DktHash hash) {
	DKT_ASSERT(typesize, DKT_ERROR_COLLECTION_INVALID_TYPE(typesize));

	return (DktSet) {
		nullptr,
		hash ? hash : DKT_DEFAULT_HASH,
		0,
		typesize
	};
}

void _dkt_set_init (DktSet *set, DktSize typesize, DktHash hash) {
	DKT_ASSERT(!set->items && !set->nbuckets && !set->typesize && !set->hash,
		DKT_ERROR_SET_INITIALIZED);
	set->typesize = typesize;
	set->hash = hash ? hash : DKT_DEFAULT_HASH;
}

void _dkt_set_grow(DktSet *set) {
	DKT_ASSERT(set, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_set_invariant(set));

	// Make a grown version of the set
	DktSet grown_set = _dkt_set_new (set->typesize, set->hash);

	grown_set.nbuckets = set->nbuckets
		? set->nbuckets * DKT_SET_GROW_FACTOR
		: DKT_SET_INIT_BUCKETS;

	grown_set.items = (struct _dkt_set_bucket *) 
		calloc(grown_set.nbuckets, DKT_SET_BUCKET_SIZE(set->typesize));

	// Put items into the grown set
	struct _dkt_set_bucket *bucket;
	for (size_t i = 0; i < set->nbuckets; ++i) {
		bucket = DKT_SET_BUCKET(i, *set);
		
		for (size_t j = 0; j < bucket->length; ++j) {
			dkt_set_add(&grown_set, (char*)(bucket + 1) + j*set->typesize);
		}
	}

	// Override old set with new one, free old allocation
	if (set->nbuckets) free(set->items);
	*set = dkt_set_release(&grown_set);
}


bool dkt_set_add(DktSet *set, const void *value) {
	DKT_ASSERT(set, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_set_invariant(set));
	DKT_ASSERT(value, DKT_ERROR_NULLPTR);

	// If set is empty, grow it
	if (!set->nbuckets) _dkt_set_grow(set);

	size_t bucket_idx = set->hash(value, set->typesize) % set->nbuckets;
	struct _dkt_set_bucket *bucket = DKT_SET_BUCKET(bucket_idx, *set);

	if (bucket->length + 1 > DKT_SET_BUCKET_CAPACITY) {
		_dkt_set_grow(set);
		// Reobtain pointer and index as growth invalidates it
		bucket_idx = set->hash(value, set->typesize) % set->nbuckets;
		bucket = DKT_SET_BUCKET(bucket_idx, *set);
	}
	
	for (unsigned short i = 0; i < bucket->length; ++i) {
		// Do not add item if present
		if ( memcmp ( (char*)(bucket + 1) + i*set->typesize, value, set->typesize) == 0)
			return false;
	}
	// Add value
	memcpy ( (char*)(bucket + 1) + bucket->length*set->typesize, value, set->typesize );
	++bucket->length;
	return true;
}


bool dkt_set_contains(DktSet *set, const void *value) {
	DKT_ASSERT(set, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_set_invariant(set));
	DKT_ASSERT(value, DKT_ERROR_NULLPTR);

	if (!set->nbuckets) return false;

	const DktSize bucket_idx = set->hash(value, set->typesize) % set->nbuckets;
	struct _dkt_set_bucket *bucket = DKT_SET_BUCKET(bucket_idx, *set);

	for (unsigned short i = 0; i < bucket->length; ++i) {
		if ( memcmp( (char*)(bucket + 1) + i*set->typesize, value, set->typesize) == 0)
			return true;
	}
	return false;
}


bool dkt_set_remove(DktSet *set, const void *value) {
	DKT_ASSERT(set, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_set_invariant(set));
	DKT_ASSERT(value, DKT_ERROR_NULLPTR);

	if (!set->nbuckets) return false;

	const DktSize bucket_idx = set->hash(value, set->typesize) % set->nbuckets;
	struct _dkt_set_bucket *bucket = DKT_SET_BUCKET(bucket_idx, *set);

	// Find value
	for (unsigned short i = 0; i < bucket->length; ++i) {
		char *item = (char*)(bucket + 1) + i*set->typesize;
		if ( memcmp( item, value, set->typesize) == 0) {
			// Remove value
			// If not at the end, shift everything on top of it
			if (i != bucket->length - 1) {
				memmove( item, item+set->typesize, (bucket->length - i - 1)*set->typesize);
			}
			--bucket->length;
			return true;
		}
	}
	// No match was found
	return false;
}


void dkt_set_clear (DktSet *set) {
	DKT_DEBUG(_dkt_set_invariant(set));
	memset (set->items, 0, set->nbuckets * DKT_SET_BUCKET_SIZE(set->typesize));
}

void dkt_set_free (DktSet *set) {
	DKT_ASSERT(set, DKT_ERROR_NULLPTR);
	if (set->items) free(set->items);
	memset (set, 0, sizeof(*set));
}

DktSet dkt_set_release (DktSet *set) {
	DKT_DEBUG(_dkt_set_invariant(set));
	DKT_ASSERT(set, DKT_ERROR_NULLPTR);
	//DKT_DEBUG(_dkt_set_invariant(set));
	DktSet cpy = { set->items, set->hash, set->typesize, set->nbuckets };
	memset (set, 0, sizeof(*set));
	return cpy;
}

void _dkt_set_invariant (const DktSet *s) {
	DKT_ASSERT(s->typesize, DKT_ERROR_COLLECTION_INVALID_TYPE(s->typesize));
	if (!s->nbuckets) {
		DKT_ASSERT(!s->items, DKT_ERROR_SET_INV_LENGTH_WHILE_EMPTY);
	}
	DKT_ASSERT(s->hash, DKT_ERROR_SET_INV_HASH_NULLPTR);
}

size_t DKT_DEFAULT_HASH (const void *ptr, const size_t size) {
	size_t hash = 0;
	const unsigned char *bytes = (const unsigned char *) ptr;
	for (size_t i = 0; i < size; --i) {
		hash += bytes[i];
	}
	return hash;
}


DktSize dkt_set_size (const DktSet *set) {
	DKT_ASSERT(set, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_set_invariant(set));

	DktSize count = 0;
	// struct _dkt_set_bucket *bucket = nullptr;

	for (DktSize i = 0; i < set->nbuckets; ++i) {
		count += DKT_SET_BUCKET(i, *set)->length;
	}
	
	return count;
}

// DktSet::DktSet (const DktSet &s) :
// 	items ((struct _dkt_set_bucket *) 
// 		calloc(s.nbuckets, DKT_SET_BUCKET_SIZE(s.typesize))),
// 	nbuckets (s.nbuckets),
// 	typesize (s.typesize),
// 	hash (s.hash) 
// {
// 	DKT_DEBUG(_dkt_set_invariant(&s));
// 	memcpy (items, s.items, s.nbuckets * DKT_SET_BUCKET_SIZE(s.typesize));
// }

DktSet dkt_set_copy (const DktSet *set) {
	DKT_DEBUG(_dkt_set_invariant(set));

	DktSet cpy = {
		((struct _dkt_set_bucket *) 
			calloc(set->nbuckets, DKT_SET_BUCKET_SIZE(set->typesize))),
		set->hash,
		set->nbuckets,
		set->typesize,
	};

	memcpy (cpy.items, set->items, set->nbuckets * DKT_SET_BUCKET_SIZE(set->typesize));
	return cpy;
}

//#undef DKT_SET_BUCKET
//#undef DKT_SET_BUCKET_CAPACITY
//#undef DKT_SET_BUCKET_OFFSET


#endif // SET IMPLEMENTATION


#ifdef DEVKIT_MAP_IMPLEMENTATION

#ifdef __cplusplus // C++ extensions implementation

DktMap::DktMap (DktHash hash) :
	items (nullptr), hash (hash ? hash : DKT_DEFAULT_HASH),
	nbuckets (0), typesize (0),
	key_typesize (0), value_typesize (0) {}

DktMap::DktMap ( 
	struct _dkt_set_bucket *items, 
	DktHash hash,     DktSize nbuckets, 
	DktSize typesize, DktSize key_typesize, 
	DktSize value_typesize
) :
	items (items), hash (hash), nbuckets (nbuckets),
	typesize (typesize), key_typesize (key_typesize),
	value_typesize (value_typesize) 
{
	DKT_DEBUG(_dkt_map_invariant(this));
}


#endif

void _dkt_map_invariant (const DktMap *map) {
	_dkt_set_invariant ((DktSet*) map);
	DKT_ASSERT(map->key_typesize, DKT_ERROR_COLLECTION_INVALID_TYPE(map->key_typesize));
	DKT_ASSERT(map->value_typesize, DKT_ERROR_COLLECTION_INVALID_TYPE(map->value_typesize));
	DKT_ASSERT(map->key_typesize + map->value_typesize <= map->typesize,
			DKT_ERROR_MAP_INV_KV_PAIR_SIZE(map->key_typesize, map->value_typesize, map->typesize));
}

DktSize _dkt_map_alignment (const DktSize key_t, const DktSize value_t) {
	DktSize alignment = 1;
	DktSize biggest = (key_t > value_t) ? key_t : value_t;

	while (alignment < biggest && alignment < 8)
		alignment <<= 1;

	return alignment;
}

DktSize _dkt_map_pair_size (const DktSize key_t, const DktSize value_t) {
	DktSize alignment = _dkt_map_alignment(key_t, value_t);
	DktSize ks = 0, vs = 0;

	while (ks < key_t) ks += alignment;
	while (vs < value_t) vs += alignment;

	return ks + vs;
}


DktMap _dkt_map_new (const DktSize key_t, const DktSize value_t, const DktHash hash) {
	DKT_ASSERT(key_t, DKT_ERROR_COLLECTION_INVALID_TYPE(key_t));
	DKT_ASSERT(value_t, DKT_ERROR_COLLECTION_INVALID_TYPE(key_t));

	DktSize pair_size = _dkt_map_pair_size(key_t, value_t);

	struct _dkt_set_bucket *
		items = (struct _dkt_set_bucket *) calloc(DKT_SET_INIT_BUCKETS, DKT_SET_BUCKET_SIZE(pair_size));

	return (DktMap) {
		items,
		(hash) ? hash : DKT_DEFAULT_HASH,
		DKT_SET_INIT_BUCKETS,
		(DktSize) pair_size,
		key_t,
		value_t
	};
}

void _dkt_map_init (DktMap *map, const DktSize key_t, const DktSize value_t, DktHash hash) {
	DKT_ASSERT(!map->key_typesize && !map->value_typesize &&
			!map->items && !map->nbuckets && !map->typesize,
			DKT_ERROR_MAP_INITIALIZED);
	map->hash = hash ? hash : DKT_DEFAULT_HASH;
	map->key_typesize = key_t;
	map->value_typesize = value_t;
	map->typesize = _dkt_map_pair_size(key_t, value_t);
}

DktMap dkt_map_copy (const DktMap *map) {
	DKT_DEBUG(_dkt_map_invariant(map));
	DktMap cpy = {
		map->nbuckets
			? (struct _dkt_set_bucket *) calloc (map->nbuckets, DKT_SET_BUCKET_SIZE(map->typesize))
			: nullptr,
		map->hash,
		map->nbuckets,
		map->typesize,
		map->key_typesize,
		map->value_typesize
	};
	if (map->nbuckets)
		memcpy (cpy.items, map->items, map->nbuckets * DKT_SET_BUCKET_SIZE(map->typesize));
	return cpy;
}

void _dkt_map_grow (DktMap *map) {
	DktMap grown_map = {
		nullptr,
		map->hash,
		0,
		map->typesize,
		map->key_typesize,
		map->value_typesize,
	};

	grown_map.nbuckets = map->nbuckets
		? map->nbuckets * DKT_SET_GROW_FACTOR
		: DKT_SET_INIT_BUCKETS;

	grown_map.items = (struct _dkt_set_bucket*)
		calloc (grown_map.nbuckets, DKT_SET_BUCKET_SIZE(grown_map.typesize));

	// Loop through every bucket and items to add them to the grown map
	struct _dkt_set_bucket *bucket = nullptr; 
	char *first_item = nullptr,
		  *key = nullptr,
		  *value = nullptr;
	const DktSize align = _dkt_map_alignment(map->key_typesize, map->value_typesize);
	for (DktSize b = 0; b < map->nbuckets; ++b) {
		// Obtain bucket and first item
		bucket = DKT_SET_BUCKET(b, *(DktSet*)map);
		first_item = (char*) (bucket + 1);

		for (size_t i = 0; i < bucket->length; ++i) {
			key = first_item + i * map->typesize;
			value = key + align;
			dkt_map_add(&grown_map, key, value);
		}
	}

	if (map->nbuckets) free(map->items);
	*map = grown_map;
}

bool dkt_map_add (DktMap *map, const void *key, const void *value) {
	DKT_ASSERT(map, DKT_ERROR_NULLPTR);
	DKT_ASSERT(key, DKT_ERROR_NULLPTR);
	DKT_ASSERT(value, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_map_invariant(map));

	size_t bucket_idx = map->hash(key, map->key_typesize) % map->nbuckets;

	struct _dkt_set_bucket *bucket = DKT_SET_BUCKET(bucket_idx, *map);

	if (bucket->length + 1 > DKT_SET_BUCKET_CAPACITY) {
		_dkt_map_grow(map);
		// Reobtain pointer and index as growth invalidates it
		bucket_idx = map->hash(key, map->key_typesize) % map->nbuckets;
		bucket = DKT_SET_BUCKET(bucket_idx, *map);
	}
	
	for (unsigned short i = 0; i < bucket->length; ++i) {
		// Do not add item if present
		char *pair = (char*)(bucket + 1) + i*map->typesize;
		if ( memcmp( pair, key, map->key_typesize) == 0) {
			return false;
		}
	}

	// Add value
	const DktSize align = _dkt_map_alignment(map->key_typesize, map->value_typesize);
	char *pair_location = (char*)(bucket + 1) + bucket->length*map->typesize;
	char *value_location = pair_location + align;
	memcpy( pair_location,  key,   map->key_typesize);
	memcpy( value_location, value, map->value_typesize);

	++bucket->length;
	return true;
}

bool dkt_map_remove (DktMap *map, const void *key) {
	DKT_ASSERT(map, DKT_ERROR_NULLPTR);
	DKT_ASSERT(key, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_map_invariant(map));
	const DktSize bucket_idx = map->hash(key, map->key_typesize) % map->nbuckets;
	struct _dkt_set_bucket *bucket = DKT_SET_BUCKET(bucket_idx, *map);

	// Find value
	for (unsigned short i = 0; i < bucket->length; ++i) {
		char *pair = (char*)(bucket + 1) + i*map->typesize;
		if ( memcmp( pair, key, map->key_typesize) == 0) {
			// Remove value
			// If not at the end, shift everything on top of it
			if (i != bucket->length - 1) {
				memmove( pair, pair+map->typesize, (bucket->length - i - 1)*map->typesize);
			}
			--bucket->length;
			return true;
		}
	}
	// No match was found
	return false;
}

bool dkt_map_contains (const DktMap *map, const void *key) {
	DKT_ASSERT(map, DKT_ERROR_NULLPTR);
	DKT_ASSERT(key, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_map_invariant(map));
	const DktSize bucket_idx = map->hash(key, map->key_typesize) % map->nbuckets;

	struct _dkt_set_bucket *bucket = DKT_SET_BUCKET(bucket_idx, *map);

	char *pair = nullptr;
	for (unsigned short i = 0; i < bucket->length; ++i) {
		pair = (char*)(bucket + 1) + i*map->typesize;
		if ( memcmp( pair, key, map->typesize) == 0)
			return true;
	}
	return false;
}

bool dkt_map_set (DktMap *map, const void *key, const void *value) {
	DKT_ASSERT(map, DKT_ERROR_NULLPTR);
	DKT_ASSERT(key, DKT_ERROR_NULLPTR);
	DKT_ASSERT(value, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_map_invariant(map));

	size_t bucket_idx = map->hash(key, map->key_typesize) % map->nbuckets;
	struct _dkt_set_bucket *bucket = DKT_SET_BUCKET(bucket_idx, *map);

	// Try to find key
	for (unsigned short i = 0; i < bucket->length; ++i) {
		char *pair = (char*)(bucket + 1) + i*map->typesize;
		if ( memcmp( pair, key, map->key_typesize) == 0 ) {
			char *pair_value = pair + map->typesize / 2;
			memcpy( pair_value, value, map->value_typesize);
			return true;
		}
	}
	
	// Add value if not found

	if (bucket->length + 1 > DKT_SET_BUCKET_CAPACITY) {
		_dkt_map_grow(map);
		// Reobtain pointer and index as growth invalidates it
		bucket_idx = map->hash(key, map->key_typesize) % map->nbuckets;
		bucket = DKT_SET_BUCKET(bucket_idx, *map);
	}

	const DktSize align = _dkt_map_alignment(map->key_typesize, map->value_typesize);
	char *pair_location = (char*)(bucket + 1) + bucket->length*map->typesize;
	char *value_location = pair_location + align;
	memcpy( pair_location,  key,   map->key_typesize);
	memcpy( value_location, value, map->value_typesize);

	++bucket->length;
	return false;
}

void * dkt_map_get (const DktMap *map, const void *key) {
	DKT_ASSERT(map, DKT_ERROR_NULLPTR);
	DKT_ASSERT(key, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_map_invariant(map));
	const DktSize bucket_idx = map->hash(key, map->key_typesize) % map->nbuckets;

	struct _dkt_set_bucket *bucket = DKT_SET_BUCKET(bucket_idx, *map);
	char *pair;
	for (unsigned short i = 0; i < bucket->length; ++i) {
		pair = (char*)(bucket + 1) + i*map->typesize;
		if ( memcmp( pair, key, map->key_typesize) == 0) {
			DktSize align = _dkt_map_alignment(map->key_typesize, map->value_typesize);
			return pair + align;
		}
	}
	return nullptr;
}

void dkt_map_clear (DktMap *map) {
	DKT_ASSERT(map, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_map_invariant(map));
	memset (map->items, 0, map->nbuckets * DKT_SET_BUCKET_SIZE(map->typesize));
}

void dkt_map_free (DktMap *map) {
	DKT_ASSERT(map, DKT_ERROR_NULLPTR);
	if (map->items) free(map->items);
	memset ((void*)map, 0, sizeof(*map));
}

DktSize dkt_map_size (const DktMap *map) {
	DKT_ASSERT(map, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_map_invariant(map));
	DktSize count = 0;
	// struct _dkt_set_bucket *bucket = nullptr;

	for (DktSize i = 0; i < map->nbuckets; ++i) {
		count += DKT_SET_BUCKET(i, *map)->length;
	}
	
	return count;
}

DktMap dkt_map_release (DktMap *map) {
	DKT_ASSERT(map, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_map_invariant(map));
	DktMap cpy = {
		map->items,
		map->hash,
		map->nbuckets,
		map->typesize,
		map->key_typesize,
		map->value_typesize
	};
	memset (map, 0, sizeof(*map));
	return cpy;
}

#ifndef DEVKIT_NO_FOREACH

DktSetIterator dkt_map_iterator (const DktMap *map) {
	DKT_ASSERT(map, DKT_ERROR_NULLPTR);
	DKT_DEBUG(_dkt_map_invariant(map));
	struct _dkt_set_bucket 
		*start = map->items,
		*end = DKT_SET_BUCKET(map->nbuckets, *map);
	
	for (DktSize i = 1; !start->length && start != end; ++i) {
		start = DKT_SET_BUCKET(i, *map);
	}

	return (DktSetIterator) {
		_dkt_set_advance,
		(char*) (start + 1),
		(char*) (end + 1),
		start,
		map->typesize,
	};
}

#endif

#endif // MAP IMPLEMENTATION



/* MATH IMPLEMENTATION */

#ifdef DEVKIT_MATH_IMPLEMENTATION

#ifdef __cplusplus // C++ extensions implementation

DktVector::DktVector(DktFloat *items, DktSize length) :
	items (items), length (length) {}

DktVector::DktVector(DktSize length) :
	items ( (DktFloat*) calloc(length, sizeof(DktFloat)) ),
	length (length) 
{}


auto DktVector::operator [] (const DktSize i) -> DktFloat &
{
	return this->items[i];
}
auto DktVector::operator [] (const DktSize i) const -> const DktFloat &
{
	return this->items[i];
}

auto DktVector::operator += (const DktVector &v) -> DktVector &
{
	dkt_vec_sum (this, &v);
	return *this;
}
auto DktVector::operator *= (const DktFloat &scalar) -> DktVector &
{
	dkt_vec_scale (this, scalar);
	return *this;
}
auto DktVector::operator == (const DktVector &v) const -> bool
{
	return dkt_vec_equals(this, &v);
}
 
DktMatrix::DktMatrix(DktFloat *items, DktSize length, DktSize rows, DktSize cols) :
	DktVector(items, length),
	rows (rows), 
	columns (cols) 
{ }

DktMatrix::DktMatrix(DktSize rows, DktSize cols) : 
	DktVector (nullptr, rows*cols),
	rows (rows), 
	columns (cols)
{
	items = (DktFloat*) calloc(this->length, sizeof(DktFloat));
}

#if __cplusplus > 202300L
auto DktMatrix::operator [] (const DktSize r, const DktSize c) -> DktFloat &
{
	return this->items[c + r*this->columns];
}
#endif
auto DktMatrix::operator += (const DktMatrix &v) -> DktMatrix &
{
	sum(v);
	return *this;
}
auto DktMatrix::operator *= (const DktFloat &scalar) -> DktMatrix &
{
	DktVector::operator *= (scalar);
	return *this;
}
auto DktMatrix::operator ~ () -> DktMatrix &
{
	dkt_mat_transpose(this);
	return *this;
}
auto DktMatrix::operator == (const DktMatrix &v) const -> bool
{
	return dkt_mat_equals(this, &v);
}


#endif // C++ extensions implementation

#ifndef DEVKIT_NO_FOREACH

inline void _dkt_vec_advance (DktIterator *it) {
	it->ptr += sizeof(DktFloat);
}

inline DktVectorIterator dkt_vec_iterator (DktVector *v) {
	return (DktVectorIterator) {
		_dkt_vec_advance,
		(char*) v->items,
		(char*) dkt_vec_at(v, v->length),
	};
}

inline DktVectorIterator dkt_mat_iterator (DktMatrix *m) {
	return dkt_vec_iterator((DktVector*) m);
}

#endif

void _dkt_vec_invariant (const DktVector v) {
	DKT_ASSERT (v.items, DKT_ERROR_VEC_INV_NULLPTR)
	DKT_ASSERT (v.length, DKT_ERROR_VEC_DIM_INVALID(v.length))
}
void _dkt_mat_invariant (const DktMatrix m) {
	DKT_ASSERT (m.items, DKT_ERROR_MAT_INV_NULLPTR)
	DKT_ASSERT (m.length, DKT_ERROR_MAT_DIM_INVALID(m.length))
	DKT_ASSERT (m.rows * m.columns == m.length, 
		DKT_ERROR_MAT_INV_RCL_MISMATCH(m.rows, m.columns, m.length))
}

DktVec2 dkt_vec2_new( DktFloat x, DktFloat y) {
	return (DktVec2) { x, y};
}
void dkt_vec2_sum( DktVec2 *v, DktVec2 w) {
	DKT_ASSERT (v, DKT_ERROR_NULLPTR);
	v->x += w.x;
	v->y += w.y;
}
void dkt_vec2_sub( DktVec2 *v, DktVec2 w) {
	DKT_ASSERT (v, DKT_ERROR_NULLPTR);
	v->x -= w.x;
	v->y -= w.y;
}
void dkt_vec2_scale( DktVec2 *v, DktFloat scale) {
	DKT_ASSERT (v, DKT_ERROR_NULLPTR);
	v->x *= scale;
	v->y *= scale;
}
bool dkt_vec2_equals (const DktVec2 a, const DktVec2 b) {
	return a.x == b.x && a.y == b.y;
}
DktFloat dkt_vec2_mod(DktVec2 v) {
	return sqrt( pow(v.x,2) + pow(v.y,2));
}

DktVector dkt_vec2_to_vec (DktVec2 v) {
	DktVector w = dkt_vec_new (2);
	dkt_vec_init_values(&w, (DktFloat*)&v);
	return w;
}

DktVec3 dkt_vec3_new( DktFloat x, DktFloat y, DktFloat z) {
	return (DktVec3) { x, y, z};
}
void dkt_vec3_sum( DktVec3 *v, DktVec3 w) {
	DKT_ASSERT (v, DKT_ERROR_NULLPTR);
	v->x += w.x;
	v->y += w.y;
	v->z += w.z;
}
void dkt_vec3_sub( DktVec3 *v, DktVec3 w) {
	DKT_ASSERT (v, DKT_ERROR_NULLPTR);
	v->x -= w.x;
	v->y -= w.y;
	v->z -= w.z;
}
void dkt_vec3_scale( DktVec3 *v, DktFloat scale) {
	DKT_ASSERT (v, DKT_ERROR_NULLPTR);
	v->x *= scale;
	v->y *= scale;
	v->z *= scale;
}
bool dkt_vec3_equals (const DktVec3 a, const DktVec3 b) {
	return a.x == b.x && a.y == b.y && a.z == b.z;
}
DktFloat dkt_vec3_mod (DktVec3 v) {
	return cbrt( pow(v.x,3) + pow(v.y,3) + pow(v.z,3));
}

DktVector dkt_vec3_to_vec (DktVec3 v) {
	DktVector w = dkt_vec_new (3);
	dkt_vec_init_values(&w, (DktFloat*)&v);
	return w;
}


DktVector dkt_vec_new (const DktSize length) {
	DKT_ASSERT (length, DKT_ERROR_VEC_DIM_INVALID(length))
	return (DktVector) {
		(DktFloat *) calloc( length, sizeof(DktFloat)),
		length,
	};
}

void dkt_vec_init( DktVector *v, const DktSize length, DktFloat values[]) {
	DKT_ASSERT(v, DKT_ERROR_NULLPTR);
	DKT_ASSERT(values, DKT_ERROR_NULLPTR);
	DKT_ASSERT(length != 0, DKT_ERROR_COLLECTION_EMPTY);
	memcpy((DktSize*)&v->length, &length, sizeof(v->length));
	memcpy(v->items, values, length*sizeof(DktFloat));
}

void dkt_vec_init_values (DktVector *v, DktFloat values[]) {
	DKT_ASSERT(v, DKT_ERROR_NULLPTR);
	DKT_ASSERT(values, DKT_ERROR_NULLPTR);
	DKT_DEBUG (
		// DktView view_v = { v.items, }
	)
	memcpy(v->items, values, v->length*sizeof(DktFloat));
}


void dkt_vec_free (DktVector *v) {
	DKT_ASSERT(v, DKT_ERROR_NULLPTR);
	free( v->items);
	memset((void*)v, 0, sizeof(*v));
}


DktMatrix dkt_vec_as_mat(const DktVector *v) {
	DKT_ASSERT (v, DKT_ERROR_NULLPTR)
	return (DktMatrix) { v->items, v->length, 1, v->length };
}

DktVector dkt_vec_copy(const DktVector *v) {
	DKT_ASSERT (v, DKT_ERROR_NULLPTR)
	DktFloat *copy = (DktFloat *) calloc(v->length, sizeof(DktFloat));
	memcpy(copy, v->items, v->length * sizeof(DktFloat));
	return (DktVector) { copy, v->length };
}


DktFloat* dkt_vec_at( DktVector *v, DktSize index) {
	DKT_ASSERT (v, DKT_ERROR_NULLPTR)
	DKT_ASSERT (index < v->length, DKT_ERROR_OUT_OF_BOUNDS(index, v->length))
	return v->items + index;
}


bool dkt_vec_equals( const DktVector *v, const DktVector *other) {
	if (v->length != other->length) return false;
	for (size_t idx = 0; idx < v->length; idx++) {
		if ( v->items[idx] != other->items[idx]) 
			return false;
	}
	return true;
}


void dkt_vec_sum( DktVector *v, const DktVector *other) {
	DKT_DEBUG(
		DKT_ASSERT(v->items, DKT_ERROR_NULLPTR);
		DKT_ASSERT(other->items, DKT_ERROR_NULLPTR);
		DKT_ASSERT(v->length == other->length, DKT_ERROR_VEC_DIFF_LENGTH(v->length, other->length));
	)
	for (DktSize idx = 0; idx < v->length; idx++)
		v->items[idx] += other->items[idx];
}

void dkt_vec_sub( DktVector *v, const DktVector *other) {
	DKT_DEBUG(
		DKT_ASSERT(v->items, DKT_ERROR_NULLPTR);
		DKT_ASSERT(other->items, DKT_ERROR_NULLPTR);
		DKT_ASSERT(v->length == other->length, DKT_ERROR_VEC_DIFF_LENGTH(v->length, other->length));
	)
	for (DktSize idx = 0; idx < v->length; idx++)
		v->items[idx] -= other->items[idx];
}


void dkt_vec_scale( DktVector *v, const DktFloat scalar) {
	DKT_ASSERT(v->items, DKT_ERROR_NULLPTR);
	for (DktSize idx = 0; idx < v->length; idx++) {
		v->items[idx] *= scalar;
	}
}


bool dkt_vec_iszero(const DktVector *v) {
	DKT_DEBUG(
		DKT_ASSERT(v->items, DKT_ERROR_NULLPTR);
	)
	for ( DktSize idx = 0; idx < v->length; idx++) {
		if ( v->items[idx] != 0)
			return false;
	}
	return true;
}

DktVector dkt_vec_release (DktVector *v) {
	DktFloat *items = v->items;
	const DktSize length = v->length;
	memset ((void*)v, 0, sizeof(*v));
	return (DktVector) { items, length };
}


DktMatrix dkt_mat_new( DktSize rows, DktSize columns) {
	return (DktMatrix) {
		(DktFloat*) calloc( rows*columns, sizeof(long)),
		rows*columns,
		columns,
		rows,
	};
}


void dkt_mat_init (DktMatrix *m, const DktSize cols, const DktSize rows, DktFloat values[]) {
	DKT_ASSERT(m && m->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT(cols != 0, DKT_ERROR_MAT_DIM_INVALID(cols));
	DKT_ASSERT(rows != 0, DKT_ERROR_MAT_DIM_INVALID(rows));
	DKT_ASSERT(values, DKT_ERROR_NULLPTR);
	// Initialize length with some dirty tricks to bypass the 'const' qualifier
	memcpy((size_t*)&m->length, (size_t[]){cols*rows}, sizeof(size_t));
	m->columns = cols;
	m->rows = rows;
	memcpy(m->items, values, sizeof(DktFloat)*cols*rows);
}

void dkt_mat_init_values (DktMatrix *m, DktFloat values[]) {
	DKT_ASSERT(m->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT(m->length, DKT_ERROR_MAT_DIM_INVALID(m->length));
	DKT_ASSERT(values, DKT_ERROR_NULLPTR);
	memcpy(m->items, values, sizeof(DktFloat)*m->length);
}


void dkt_mat_free(DktMatrix *m) {
	DKT_ASSERT(m && m->items, DKT_ERROR_NULLPTR);
	if (m->items) free(m->items);
	memset((void*)m, 0, sizeof(*m));
}

DktVector dkt_mat_as_vec(const DktMatrix *m) {
	return (DktVector) { m->items, m->length };
}

DktMatrix dkt_mat_copy(const DktMatrix *m) {
	DKT_ASSERT(m->items, DKT_ERROR_NULLPTR);
	DktFloat *copy = (DktFloat*) calloc(m->length, sizeof(DktFloat));
	memcpy(copy, m->items, m->length * sizeof(DktFloat));
	return (DktMatrix) {
		copy,
		m->length,
		m->columns,
		m->rows
	};
}


DktFloat* dkt_mat_at(DktMatrix *m, DktSize col, DktSize row) {
	DKT_ASSERT(m->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT(col < m->columns, DKT_ERROR_OUT_OF_BOUNDS(col, m->columns));
	DKT_ASSERT(row < m->rows,    DKT_ERROR_OUT_OF_BOUNDS(row, m->rows));
	return &m->items[m->columns*row + col];
}


bool dkt_mat_equals( const DktMatrix *A, const DktMatrix *B) {
	DKT_ASSERT(A->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT(B->items, DKT_ERROR_NULLPTR);
	return ( A->rows == B->rows && A->columns == B->columns)
		? ( memcmp( A->items, B->items, A->length))
			? true
			: false
		: false;
}


void dkt_mat_transpose( DktMatrix *m) {
	DKT_ASSERT(m && m->items, DKT_ERROR_NULLPTR);
	DktFloat *buffer = (DktFloat *) calloc(m->length, sizeof(DktFloat));
	memcpy( buffer, m->items, m->length*sizeof(DktFloat));

	DktSize temp = m->columns;
	m->columns = m->rows;
	m->rows = temp;

	for ( DktSize row = 0; row < m->rows; row++)
		for ( DktSize col = 0; col < m->columns; col++)
			m->items[m->columns*row + col] = buffer[m->rows*col + row];

	free(buffer);
}


void dkt_mat_sum( DktMatrix *dest, DktMatrix *other) {
	DKT_ASSERT( dest->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT(other->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT( dest->rows == other->rows && dest->columns == other->columns,
		DKT_ERROR_MAT_DIFF_SIZE(other->rows, other->columns, dest->rows, dest->columns));
	for (size_t i = 0; i < dest->length; ++i)
		dest->items[i] += other->items[i];
}

void dkt_mat_sub (DktMatrix *dest, DktMatrix *other) {
	DKT_ASSERT( dest->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT(other->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT( dest->rows == other->rows && dest->columns == other->columns,
			DKT_ERROR_MAT_DIFF_SIZE(other->rows, other->columns, dest->rows, dest->columns));
	for (size_t i = 0; i < dest->length; ++i)
		dest->items[i] -= other->items[i];
}

void dkt_mat_scale   (DktMatrix *m, const DktFloat scalar) {
	dkt_vec_scale ((DktVector*) m, scalar);
}

void dkt_mat_mul (DktMatrix *__restrict out, const DktMatrix *A, const DktMatrix *B) {
	DKT_ASSERT (out != A, DKT_ERROR_PTR_OVERLAP(out, A))
	DKT_ASSERT (out != B, DKT_ERROR_PTR_OVERLAP(out, B))
	DKT_ASSERT (A->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT (B->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT (A->columns == B->rows,
		DKT_ERROR_MAT_DIFF_SIZE (A->rows, A->columns, B->rows, B->columns));
	dkt_mat_release(out);
	*out = dkt_mat_new(A->rows, B->columns);
	DktFloat *r;
	for (size_t row = 0; row < out->rows; row++) {
		for (size_t idx = 0; idx < A->columns; idx++) {
			for (size_t col = 0; col < out->columns; col++) {
				r = out->items+(out->columns*row + col);

				*r += A->items[row*A->columns + idx]
					* B->items[col + idx*B->columns];
			}
		}
	}
}

bool dkt_mat_iszero( const DktMatrix *m) {
	for ( size_t idx = 0; idx < m->length; idx++) {
		if ( m->items[idx] != 0)
			return false;
	}
	return true;
}

DktMatrix dkt_mat_release (DktMatrix *m) {
	DktMatrix copy;
	memcpy ((void*)&copy, m, sizeof(copy));
	memset ((void*)m, 0, sizeof(*m));
	return copy;
}


DktVec2 dkt_mat_to_vec2	(const DktMatrix *m) {
	DKT_ASSERT(m->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT(m->length == 2, DKT_ERROR_MAT_DIM_INVALID(m->length));
	return (DktVec2) {
		.x = m->items[0],
		.y = m->items[1]
	};
}

DktVec3 dkt_mat_to_vec3	(const DktMatrix *m) {
	DKT_ASSERT(m->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT(m->length == 3, DKT_ERROR_MAT_DIM_INVALID(m->length));
	return (DktVec3) {
		.x = m->items[0],
		.y = m->items[1],
		.z = m->items[2]
	};
}

DktVec2	dkt_vec_to_vec2(const DktVector *v) {
	DKT_ASSERT(v->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT(v->length == 2, DKT_ERROR_VEC_DIM_INVALID(v->length));
	return (DktVec2) {
		.x = v->items[0],
		.y = v->items[1]
	};
}

DktVec3 	dkt_vec_to_vec3(const DktVector *v) {
	DKT_ASSERT(v->items, DKT_ERROR_NULLPTR);
	DKT_ASSERT(v->length == 3, DKT_ERROR_VEC_DIM_INVALID(v->length));
	return (DktVec3) {
		.x = v->items[0],
		.y = v->items[1],
		.z = v->items[2]
	};
}

#endif // MATH IMPLEMENTATION

#ifndef __cplusplus
#undef __restrict
#endif

#ifdef DEVKIT_COMPAT
#undef nullptr
#endif

#endif // _DEVKIT_NEEDS_COMPAT
#endif // _DEVKIT_UNSUPPORTED
#endif // _DEVKIT_H
