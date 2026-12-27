#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "st.h"
#include "bidi.h"

void *
xrealloc(void *ptr, size_t size)
{
	void *p = realloc(ptr, size);
	assert(p);
	return p;
}

int
main(void)
{
	Glyph cells[] = {{.u='A'}, {.u=' '}, {.u=0x67e, .fg=3},
		{.u=0x628}, {.u=' '}, {.u='1'}, {.u='2'}, {.u=' '}};
	Line v;
	int i;

	assert(isarabic(0x67e) && isarabic(0xfb58) && isarabic(0xfe90));
	assert(!isarabic(0x5d0) && !isarabic(0x41));
	bidiresize(2);
	v = bidiline(cells, 1, LEN(cells));
	assert(v != cells && cells[2].u == 0x67e);
	assert(v[0].u == 'A' && v[2].u == '1' && v[3].u == '2');
	/* Final beh and initial peh in visual order. */
	assert(v[5].u == 0xfe90 && v[6].u == 0xfb58 && v[6].fg == 3);
	assert(visualcol(2, 1) == 6);
	for (i = 0; i < LEN(cells); i++)
		assert(logicalcol(visualcol(i, 1), 1) == i);
	cells[0].mode = ATTR_WIDE;
	cells[1].mode = ATTR_WDUMMY;
	assert(bidiline(cells, 1, LEN(cells)) == cells);
	assert(logicalcol(2, 1) == 2);
	bidiresize(1);
	assert(bidiline(cells + 4, 0, 4) == cells + 4);
	return 0;
}
