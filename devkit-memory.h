#ifndef _DEVKIT_ARENA_H
#define _DEVKIT_ARENA_H


//#define DEVKIT_DEV
#ifdef DEVKIT_DEV
#define DEVKIT_IMPLEMENTATION
#endif

#ifndef _DEVKIT_H
#if !defined(__cplusplus) && defined(__STDC__) && __STDC_VERSION__ < 202311L
#define nullptr NULL
#include <stdbool.h>
#endif

typedef unsigned int DktSize;
#endif

#ifdef DEVKIT_IMPLEMENTATION
#define DEVKIT_ARENA_IMPLEMENTATION
#define DEVKIT_PAGE_ALLOCATOR_IMPLEMENTATION
#endif

#ifdef __cplusplus
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <cstdio>
#else
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
#endif


/* 
 * #########
 * # ARENA #
 * #########
 */

struct DktArena;
typedef struct DktArena DktArena;

#ifdef DEVKIT_STRIP_PREFIXES
typedef DktArena Arena;

#define arena_new    	dkt_arena_new
#define arena_alloc   	dkt_arena_alloc
#define arena_reset   	dkt_arena_reset
#define arena_dealloc 	dkt_arena_dealloc
#define arena_free		dkt_arena_free
#endif


extern DktArena dkt_arena_new( size_t size, bool noreset); // Constructor

/* Reserve 'size' bytes of memory to a new pointer */
extern void* dkt_arena_alloc( DktArena *arena, size_t size);
/* Reset arena cursor to zero */
extern void dkt_arena_reset( DktArena *arena);
extern void dkt_arena_free( const DktArena *arena);

/* 
 * NOTE: this function moves the cursor back to 'ptr' in 'arena',
 * basically invalidating every other ptr allocated after 'ptr'.
 * Use cautiously to deallocate only what you want to. 
 * The order in which things have been allocated matters.
 */
extern void dkt_arena_dealloc( DktArena *arena, void* ptr);


/* Struct definition */

struct DktArena {
	void *data;
	size_t size;
	size_t cursor;
	bool noreset;

#ifdef __cplusplus
	friend DktArena dkt_arena_new( size_t size, bool noreset);

	protected:
	DktArena (void *_data, size_t _size, size_t _cursor, bool _noreset = false) :
		data(_data), size(_size), cursor(_cursor), noreset(_noreset) {}

	public:
	DktArena () = delete;
	DktArena (size_t size, bool noreset = false) :
		data(malloc(size)), size(size),
		cursor(0), noreset(noreset) {}

	DktArena (DktArena &&a) :
		data(a.data), size(a.size), cursor(a.cursor), noreset(a.noreset)
	{ 
		std::memset((void*)&a, 0, sizeof(a)); 
	}

	auto operator = (DktArena &&a) -> DktArena &
	{ 
		std::memcpy((void*)this, &a, sizeof(a)); 
		std::memset((void*)&a, 0, sizeof(a)); 
		return *this; 
	}

	~DktArena() { dkt_arena_free(this); }

	DktArena (const DktArena &) = delete;
	auto operator = (const DktArena &) = delete;

	template <typename type>
	inline auto alloc () -> type *  { return dkt_arena_alloc(this, sizeof(type)); }
	inline auto reset ()            { dkt_arena_reset(this); }
	inline auto dealloc (void *ptr) { dkt_arena_dealloc(this, ptr); }

#endif
};



/*
 * ##################
 * # PAGE ALLOCATOR #
 * ##################
 */

struct _dkt_page {
	struct _dkt_page *next;
};

struct DktPageAllocator;
typedef struct DktPageAllocator DktPageAllocator;


struct _dkt_page * _dkt_page_new (DktSize page_size);
DktPageAllocator dkt_page_allocator_new (DktSize page_size);

void * dkt_page_alloc (DktPageAllocator *pa, DktSize size);
void dkt_page_allocator_free (const DktPageAllocator *pa);

DktSize dkt_page_count (const DktPageAllocator *);


struct DktPageAllocator {
	struct _dkt_page *first_page, 
						  *last_page;
	DktSize cursor;
	DktSize page_size;

#ifdef __cplusplus
	friend DktPageAllocator dkt_page_allocator_new (DktSize page_size);

	protected:
	DktPageAllocator (_dkt_page *fp, _dkt_page *lp, DktSize cur, DktSize psize) :
		first_page(fp), last_page(lp), cursor(cur), page_size(psize) {}

	public:
	DktPageAllocator () = delete;
	DktPageAllocator (DktSize page_size) :
		first_page(_dkt_page_new(page_size)), last_page(nullptr),
		cursor(0), page_size(page_size)
	{
		last_page = first_page;
	}

	DktPageAllocator (DktPageAllocator &&pa) :
		first_page(pa.first_page), last_page(pa.last_page),
		cursor(pa.cursor), page_size(pa.page_size)
	{
		std::memset((void*)&pa, 0, sizeof(pa));
	}

	auto operator = (DktPageAllocator &&pa) -> DktPageAllocator &
	{
		std::memcpy((void*)this, &pa, sizeof(pa));
		std::memset((void*)&pa, 0, sizeof(pa));
		return *this;
	}

	~DktPageAllocator() { dkt_page_allocator_free(this); }

	DktPageAllocator (const DktPageAllocator &) = delete;
	auto operator = (const DktPageAllocator &) = delete;

	template <typename type>
	inline auto alloc ()            -> type *  { return dkt_page_alloc(this, sizeof(type)); }
	inline auto page_count () const -> DktSize { return dkt_page_count(this); }

#endif
};


/* IMPLEMENTATION */


#ifdef DEVKIT_ARENA_IMPLEMENTATION

DktArena dkt_arena_new( size_t size, bool noreset) {
	void *data = malloc( size);
	return (DktArena) {
		data,
		size,
		0,
		noreset
	};
}


void* dkt_arena_alloc( DktArena *arena, size_t size) {
	if (size > arena->size) {
		printf("DktArena is too small for allocation of size %lu! (max size : %lu)\n", size, arena->size);
		return nullptr;
	}
	if (size > arena->size - arena->cursor) {
		if ( arena->noreset) {
			puts("DktArena has run out of memory and cannot reset!");
			return nullptr;
		}
		else dkt_arena_reset( arena);
	}

	void *newptr = (char*) arena->data + arena->cursor;
	memset( newptr, 0, size);
	arena->cursor += size;
	return newptr;
}


void dkt_arena_free( const DktArena *arena) {
	if (!arena) return;
	if (arena->data) free(arena->data);
	memset((void*)arena, 0, sizeof(*arena));
}


void dkt_arena_dealloc( DktArena *arena, void* ptr) {
	long delta = (char*) ptr - (char*) arena->data;
	assert (delta >= 0 && "DktArena: Can not free address outside of buffer!!!");
	arena->cursor = delta;
}

void dkt_arena_reset( DktArena *arena) {
	assert (!arena->noreset && "DktArena: called 'reset' action on a buffer flagged as 'noreset'!");
	arena->cursor = 0;
}

#endif

#ifdef DEVKIT_PAGE_ALLOCATOR_IMPLEMENTATION

struct _dkt_page * _dkt_page_new (DktSize page_size) {
	struct _dkt_page * page = (struct _dkt_page *) malloc (sizeof(*page) + page_size);
	memset (page, 0, sizeof(*page) + page_size);
	return page;
}

DktPageAllocator dkt_page_allocator_new (DktSize page_size) {
	DktPageAllocator allocator = {
		_dkt_page_new(page_size),
		nullptr,
		0,
		page_size,
	};

	allocator.last_page = allocator.first_page;
	
	return allocator;
}

void * dkt_page_alloc (DktPageAllocator *pa, DktSize size) {
	assert (pa->page_size > size && "'size' must be smaller than allocator page size");
	char * allocation = (char*) (pa->last_page + 1);
	allocation += pa->cursor;
	
	pa->cursor += size;
	if (pa->cursor >= pa->page_size) {
		struct _dkt_page *new_page = _dkt_page_new(pa->page_size);
		pa->last_page->next = new_page;
		pa->last_page = new_page;
		pa->cursor = size;

		allocation = (char*) (pa->last_page + 1);
	}

	return allocation;
}


void dkt_page_allocator_free (const DktPageAllocator *pa) {
	assert (pa->first_page && "Arena is already freed");
	struct _dkt_page *page, *next;

	next = pa->first_page;
	do {
		page = next;
		next = next->next;
		free (page);
	} while (next);

	memset ((void*)pa, 0, sizeof(*pa));
}

DktSize dkt_page_count (const DktPageAllocator *pa) {
	DktSize count = 1;
	struct _dkt_page *ptr = pa->first_page;
	while (ptr != pa->last_page) {
		ptr = ptr->next;
		++count;
	}
	return count;
}


#endif


#endif
