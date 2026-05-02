#include <stdio.h>
#include <windows.h>

void main() {
	int x = 10;
	int* ptr = &x;
	int cock = *ptr;
	*ptr = 20;

	printf("%d -- %p -- %d", x, ptr, cock);
	system("pause");
}
