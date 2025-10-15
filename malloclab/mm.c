/*
 * mm-naive.c - The fastest, least memory-efficient malloc package.
 * 
 * In this naive approach, a block is allocated by simply incrementing
 * the brk pointer.  A block is pure payload. There are no headers or
 * footers.  Blocks are never coalesced or reused. Realloc is
 * implemented directly using mm_malloc and mm_free.
 *
 * NOTE TO STUDENTS: Replace this header comment with your own header
 * comment that gives a high level description of your solution.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <unistd.h>
#include <string.h>

#include "mm.h"
#include "memlib.h"

/* single word (4) or double word (8) alignment */
#define ALIGNMENT 8

/* rounds up to the nearest multiple of ALIGNMENT */
#define ALIGN(size) (((size) + (ALIGNMENT-1)) & ~0x7)


#define SIZE_T_SIZE (ALIGN(sizeof(size_t)))


#define WSIZE 4 // word size in bytes
#define DSIZE 8  // double size in bytes
#define CHUNKSIZE (1 << 12) // heap extend bytes

#define MAX(x, y) ((x) > (y)? (x): (y))

// packs a size and an allocation bit into a word
#define PACK(size, alloc) ((size) | (alloc))

// gets and sets the Word at Adress p
#define GET(p) (*((unsigned int *)(p)))
#define PUT(p, word) ( *((unsigned int *)(p)) = (word) )

// read size and allocted bit from pointer
#define GET_ALLOC(p) (GET(p) & 0x1)
#define GET_SIZE(p) (GET(p) & ~0x7)

//given a payload pointer bp get the header/footer
#define HDRP(bp) ( (char *)(bp) - WSIZE )
#define FTRP(bp) ((char *)(bp) + GET_SIZE(HDRP(bp)) - DSIZE) 
/* the - DSIZE is because we habe to subtract header and footer words -> 1 DOUBLE SIZE = 8Byte */


//[header | bp/payload | footer | headerNext | bp/payload| footer]
// given bp compute adress of next bp
#define NEXT_BLKP(bp) ( (char *)(bp) 	+ GET_SIZE(HDRP((bp))) )
#define PREV_BLKP(bp) (	(char *)(bp)	- GET_SIZE(	(char *)(bp) - DSIZE)	)

/* 
 * mm_init - initialize the malloc package.
 */
 
 
static char *heap_listp = 0;

/* initialize heap with firsrt prolque headers and Epilogue headers */
static void *find_fit(size_t asize);
static void place(void *bp, size_t asize);
static void *extend_heap(size_t words);
static void *coalesce(void *ptr);
int mm_init(void)
{		
		heap_listp = mem_sbrk(4 * WSIZE);
		if(heap_listp == (void *) -1) return -1;
		//set headers
		PUT(heap_listp,0);
		PUT(heap_listp + 1 * (WSIZE), PACK(DSIZE, 1));
		PUT(heap_listp + 2 * (WSIZE), PACK(DSIZE, 1));
		PUT(heap_listp + 3 * (WSIZE), PACK(0, 1));
		
		// incr pointer of heap to one before list start
		heap_listp = heap_listp + (2 * WSIZE);
		
		// extend heap by one chunk
		if (extend_heap(CHUNKSIZE/WSIZE) == NULL)
				return -1;
    return 0;
}

static void * extend_heap(size_t words){
	//[header(size| alloc) | bp/payload | footer | epilogue] - 1 block
	char *bp;
	size_t size;
	size = (words % 2 == 0)? words * WSIZE: (words + 1) * WSIZE;
	
	//make space in VM
	bp = mem_sbrk(size);
	if(bp == (void *)-1) return NULL;
	PUT(HDRP(bp), PACK(size, 0));
	PUT(FTRP(bp), PACK(size, 0));
	// expand end block of heap
	PUT(HDRP(NEXT_BLKP(bp)), PACK(0, 1));
	
	
	// if prev was also free coalesc / combine both
	return coalesce(bp);
}

static void * coalesce(void * ptr) {
	size_t next_alloc = GET_ALLOC(HDRP(NEXT_BLKP(ptr)));
	size_t prev_alloc = GET_ALLOC(HDRP(PREV_BLKP(ptr)));

	
	if(next_alloc && prev_alloc){ //case 1
		return ptr;
	}
	else if(!next_alloc && prev_alloc){ //case 2
		size_t currSize = GET_SIZE(HDRP(ptr));
		size_t nextSize = GET_SIZE(HDRP(NEXT_BLKP(ptr)));
		size_t newSize = currSize + nextSize;
		PUT(HDRP(ptr), PACK(newSize, 0));
		PUT(FTRP(ptr), PACK(newSize,0));		
		
		return ptr;
	}
	else if(next_alloc && !prev_alloc){ // case 3
		size_t currSize = GET_SIZE(HDRP(ptr));
		size_t prevSize = GET_SIZE(HDRP(PREV_BLKP(ptr)));
		size_t newSize = currSize + prevSize;
		void * newPtr = PREV_BLKP(ptr);
		PUT(HDRP(newPtr), PACK(newSize, 0));
		PUT(FTRP(newPtr), PACK(newSize,0));	
		
		return newPtr;
	}
	else if(!next_alloc && !prev_alloc){ //case 4
		size_t currSize = GET_SIZE(HDRP(ptr));
		size_t prevSize = GET_SIZE(HDRP(PREV_BLKP(ptr)));
		size_t nextSize = GET_SIZE(HDRP(NEXT_BLKP(ptr)));
		
		size_t newSize = currSize + prevSize + nextSize;
		void * newPtr = PREV_BLKP(ptr);
		PUT(HDRP(newPtr), PACK(newSize, 0));
		PUT(FTRP(newPtr), PACK(newSize,0));	
		
		return newPtr;
	}
	
	return ptr;

}

static void* find_fit(size_t asize){
	void * curr = heap_listp;
	// look for header with size >= asize and alloc = 0
	while(GET_SIZE(HDRP(curr)) > 0){
		size_t size = GET_SIZE(HDRP(curr));
		size_t alloc = GET_ALLOC(HDRP(curr));
		if(size >= asize && alloc == 0){
			//found matching block
			return curr;
		}
		curr = NEXT_BLKP(curr);
	}
	//braak out if curr == last Element of List nothing found
	
	return NULL;
}

static void place(void *bp, size_t asize)
{
    size_t curr_size = GET_SIZE(HDRP(bp));
    size_t remaining = curr_size - asize;
    
    if (remaining >= (2 * DSIZE)) {
        // Split the block
        PUT(HDRP(bp), PACK(asize, 1));
        PUT(FTRP(bp), PACK(asize, 1));
        
        void *next_block = NEXT_BLKP(bp);
        PUT(HDRP(next_block), PACK(remaining, 0));
        PUT(FTRP(next_block), PACK(remaining, 0));
    } else {
        // Use the whole block (no splitting)
        PUT(HDRP(bp), PACK(curr_size, 1));
        PUT(FTRP(bp), PACK(curr_size, 1));
    }
}

/* 
 * mm_malloc - Allocate a block by incrementing the brk pointer.
 *     Always allocate a block whose size is a multiple of the alignment.
 */
void *mm_malloc(size_t size)
{
  size_t asize;
  size_t extendsize;
  char * bp;
  
  if(size == 0) return NULL;
  
  if(size <= DSIZE){
  	asize = 2 * DSIZE;
  }
  else{
  	asize = DSIZE * ((size + (DSIZE) + (DSIZE-1)) / DSIZE);
  }
  //search for fit pointer
  
  bp = find_fit(asize);
  if(bp != NULL){
  	place(bp, asize);
  	return bp;
  }
  
  //if not placable make new space in heap
  extendsize = MAX(CHUNKSIZE, asize);
  bp = extend_heap(extendsize/WSIZE);
  
  if(bp == NULL){
  	return NULL; // VM is FULL
  }
  
  place(bp, asize);
  
  return bp;
   
}

/*
 * mm_free - Freeing a block does nothing.
 */
void mm_free(void *ptr)
{

	size_t size = GET_SIZE(HDRP(ptr));
	
	PUT(HDRP(ptr), PACK(size,0));
	PUT(FTRP(ptr), PACK(size,0));
	
	coalesce(ptr);
}

/*
 * mm_realloc - Implemented simply in terms of mm_malloc and mm_free
 */
void *mm_realloc(void *ptr, size_t size)
{
    void *oldptr = ptr;
    void *newptr;
    size_t copySize;
    
    newptr = mm_malloc(size);
    if (newptr == NULL)
      return NULL;
    copySize = *(size_t *)((char *)oldptr - SIZE_T_SIZE);
    if (size < copySize)
      copySize = size;
    memcpy(newptr, oldptr, copySize);
    mm_free(oldptr);
    return newptr;
}














