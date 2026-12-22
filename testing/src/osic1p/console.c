#include <conio.h>
#include <unistd.h>

/* cc65's osic1p target has conio, which scrolls, and a keyboard, but no stdout: printf needs
 * write(). conio's LF only moves down a row, so a newline sends the cursor to column 0 first. */
int __fastcall__ write(int handle, const void *buf, unsigned count)
{
  const char *text = (const char *) buf;
  unsigned idx;

  (void) handle;
  for (idx = 0; idx < count; idx++) {
    if (text[idx] == '\n')
      cputc('\r');
    cputc(text[idx]);
  }

  return (int) count;
}
