#ifndef DEMO_H
#define DEMO_H

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

void demo_banner(const char *title);
void demo_section(const char *label);
void demo_note(const char *message);

#ifdef __cplusplus
}
#endif

#endif /* DEMO_H */
