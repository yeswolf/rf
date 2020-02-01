//
// Created by jetbrains on 01.02.2020.
//
#include <FreeRTOS.h>
void * operator new( size_t size )
{
return pvPortMalloc( size );
}

void * operator new[]( size_t size )
{
return pvPortMalloc(size);
}

void operator delete( void * ptr )
{
  vPortFree ( ptr );
}

void operator delete[]( void * ptr )
{
vPortFree ( ptr );
}
