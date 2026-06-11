// emitter.h  -*- mode: c; buffer-read-only: t; -*-
#ifndef JH__MUD_VOLCANO__EMITTER__H
#define JH__MUD_VOLCANO__EMITTER__H

#include <stdio.h> // FILE
#include <stddef.h> // size_t

// typedefs

typedef struct EmitElement EmitElement;
typedef struct EmitChildren EmitChildren;
typedef struct EmitString EmitString;
typedef struct EmitID EmitID;
typedef struct EmitConfig EmitConfig;

// structs

struct EmitElement
  {

    union
      {

#define X(xtok, xstruct, xprint) xstruct xtok;
#include "x-macro/element.def"
#undef X

      };

    enum
      {

#define X(xtok, xstruct, xprint) ELEMENT_KIND_##xtok,
#include "x-macro/element.def"
#undef X

      }
    kind;

  };

struct EmitChildren
  {
    EmitElement *array;
    size_t count;
  };

struct EmitString
  {
    union
      {

#define X(xtok, xstruct, xformat) xstruct xtok;
#include "x-macro/claystring.def"
#undef X

      };
    enum
      {

#define X(xtok, xstruct, xformat) STRING_KIND_##xtok,
#include "x-macro/claystring.def"
#undef X

      }
    kind;
  };

struct EmitID
  {
    union
      {

#define X(xtok, xstruct, xformat) xstruct xtok;
#include "x-macro/id.def"
#undef X

      };
    enum
      {

#define X(xtok, xstruct, xformat) ID_KIND_##xtok,
#include "x-macro/id.def"
#undef X

      }
    kind;
  };

struct EmitConfig
  {
    struct
      {

#define X(xtok, xstruct, xformat) xstruct xtok;
#include "x-macro/config.def"
#undef X

      };

    enum
      {

#define X(xtok, xstruct, xformat) CONFIG_KIND_##xtok,
#include "x-macro/config.def"
#undef X

      }
    kind;

  };


// Non-nullable.   IO side-effect.  Print e as valid clay code to f.
void emit_element(FILE *f, EmitElement *e);

#endif // ifndef JH__MUD_VOLCANO__EMITTER__H
