// emitter.c  -*- mode: c; buffer-read-only: t; -*-

#include "emitter.h"
#include <assert.h>

static constexpr int s_indent = 2;

// function prototypes
static void emit__clayid    (FILE *f, EmitID *id);
static void emit__clayconfig(FILE *f, EmitConfig *c, int indent);
static void emit__claystring(FILE *f, EmitString *s);

// function definitions
static
void emit__element(FILE *f, EmitElement *e, size_t iteration)
{
  assert(iteration < 1000 && "Overrun: check for cyclic relationship");
  assert(f != nullptr);
  assert(e != nullptr);

  int indent_0 = s_indent + (iteration * (s_indent * 2));
  int indent_1 = s_indent + indent_0;
  int indent_2 = s_indent + indent_1;

  switch (e->kind)
    {
      default: assert(false && "Unrecognized kind");

#define X(xtok, xstruct, xprint) case ELEMENT_KIND_##xtok: xprint; break;
#include "x-macro/element.def"
#undef X

    }
}

void emit_element(FILE *f, EmitElement *e)
{
  emit__element(f, e, 0);
}

static
void emit__claystring(FILE *f, EmitString *s)
{
  assert(f);
  assert(s);

  switch (s->kind)
    {
      default: assert(false && "Unreachable kind");

#define X(xtok, xstruct, xprint) case STRING_KIND_##xtok: xprint; break;
#include "x-macro/claystring.def"
#undef X

    }
}

static
void emit__clayid(FILE *f, EmitID *id)
{
  assert(f  != nullptr);
  assert(id != nullptr);

  switch (id->kind)
    {
      default: assert(false && "Unrecognized kind");

#define X(xtok, xstruct, xprint) case ID_KIND_##xtok: xprint; break;
#include "x-macro/id.def"
#undef X

    }
}

static
void emit__clayconfig(FILE *f, EmitConfig *c, int indent_0)
{
  assert(indent_0 < 8000 && "Overrun: check for cyclic relationship");
  assert(f != nullptr);
  assert(c != nullptr);

  int indent_1 = s_indent + indent_0;
  int indent_2 = s_indent + indent_1;

  switch (c->kind)
    {
      default: assert(false && "Unrecognized kind");

#define X(xtok, xstruct, xprint) case CONFIG_KIND_##xtok: xprint; break;
#include "x-macro/config.def"
#undef X

    }
}
