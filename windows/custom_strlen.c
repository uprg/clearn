/* 
cl /TC /showIncludes /O2 /Wall /Zi /DEBUG server.c /link ws2_32.lib 

cl /TC /O2 /Wall /Zi /DEBUG /fsanitize=address,undefined server.c /link ws2_32.lib

cl /TC /O2 /Wall /Zi /DEBUG /fsanitize=address,undefined windows\custom_strlen.c
*/




/*
_WIN32_WINNT:
    Tells the compiler “the minimum Windows version this program supports.”	
    0x0A00 → Windows 10/11

NTDDI_VERSION:
    Tells the SDK “the specific build (and service pack) of Windows you're targeting.”	
    NTDDI_WIN10, NTDDI_WIN10_RS4, NTDDI_WIN11

*/
#define _WIN32_WINNT 0x0A00
#define NTDDI_VERSION NTDDI_WIN10


#include <stdio.h>
#include <stddef.h>


/**
 * windows version:
 * DWORD cstrlen(WCHAR *strptr){
 *  DWORD count = 0;
 *  while (*strptr != L'\0'){
 *      strptr++;
 *      count++;
 *  }
 *  
 *  return count;
 * }
 */

size_t cstrlen(char *ptr){
    size_t count = 0;
    while (*ptr != '\0'){
        ptr++;
        count++;
    }
    
    return count;
}

int wmain(int argc, wchar_t *argv[])
{
    char ptr[] = "what";
    printf("String length: %zu", cstrlen(ptr));
    return 0;
}



/* linux exmaple */
#include <stdio.h>
#include <stddef.h>

/*
array decays into pointer, so its just pointing to first address.
we can assign a pointer like this char *ptr = &source[0];
or has a pointer as paramter in func so its automatically done

for making it a lib like with headers and all

header file content

#ifndef MYSTRING_H
#define MYSTRING_H

#include <stddef.h>

size_t my_strlen(char source[]);

#endif

MYSTRING_H is a macro that define itself and checks if it is already defined
**/
	
size_t pgstrlen(char *ptr){
    size_t count = 0;
    
    while (*ptr != '\0'){
        ptr++;
        count++;
    }
    
    return count;
}


int main()
{
    char source[] = "Hello World";
    printf("The length is %zu", pgstrlen(source));
    return 0;
}
