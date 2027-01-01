# Kivo for C

Standalone C99 implementation of Kivo 1.0. The parser, resolver, serializer
and formatter are written in C. The bundled yyjson library is used for the
JSON request interface. No Rust toolchain or runtime is required.

## Build

~~~sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
~~~

## Usage

~~~c
#include <kivo.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    const char *source = "server { port = 8080 }";
    char *result = kivo_read(source, strlen(source));
    if (!result) return 1;
    puts(result);
    kivo_free(result);
    return 0;
}
~~~

Link the CMake target kivo_c. kivo_read, kivo_canonical and kivo_format take
UTF-8 source bytes and their length. Format modes are standard, inline and
compact. kivo_execute accepts a UTF-8 JSON request with operation and source.
Operations include read, canonical, format and validate. Inline schemas use
format and inline fields.

Responses are owned NUL-terminated JSON strings. Release each with kivo_free.
A NULL return indicates an allocation or boundary failure. Processing errors
are returned as diagnostics. kivo_free(NULL) is safe.

The typed API also exposes a document and its values without requiring JSON
parsing. kivo_document_read copies the source. Values, names and text slices
borrow storage from the document and remain valid until kivo_document_free.
Slices carry byte lengths and may contain NUL bytes. On failure, an optional
diagnostics output receives a JSON response that must be freed with kivo_free.
The typed read entry point denies external imports. Use kivo_execute with
explicit authority and resources to resolve imports.




The native suite excludes conversion operations. JSON Schema validation
currently supports local references and a subset of Draft 2020-12 keywords.
External JSON Schema references are denied.

The project uses Apache 2.0. yyjson is distributed under its MIT license in
vendor/yyjson. The vendored version is 0.12.0, commit
8b4a38dc994a110abaec8a400615567bd996105f. Unicode 18.0 identifier data is
covered by vendor/LICENSE-Unicode.txt.
