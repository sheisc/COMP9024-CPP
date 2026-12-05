#ifndef HEAP_HPP
#define HEAP_HPP

using heap_size_t = unsigned long;

void *SccMalloc(heap_size_t size);
void SccFree(void *addr);
void printList(); //

//void *OurMalloc(heap_size_t size);
//void OurFree(void *addr);
#endif
