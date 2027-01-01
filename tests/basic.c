#include "kivo.h"
#include <stdio.h>
#include <string.h>

static int contains(char *result, const char *part) {
    int ok = result && strstr(result, part);
    if (!ok) fprintf(stderr, "Expected %s, got %s\n", part, result ? result : "(null)");
    kivo_free(result);
    return ok;
}
int main(void) {
    const char *source = "port = 8080";
    const char *validate = "{\"operation\":\"validate\",\"source\":\"port = 8080\","
      "\"schemas\":[{\"format\":\"kivo\",\"inline\":\"properties { port { type = \\\"string\\\" } }\"}]}";
    int ok = 1;
    ok &= contains(kivo_read(source, strlen(source)), "\"native\"");
    ok &= contains(kivo_canonical(source, strlen(source)), "\"text\"");
    ok &= contains(kivo_format(source, strlen(source), "compact"), "\"text\"");
    ok &= contains(kivo_read("port = [", 8), "KIVO_SYNTAX");
    ok &= contains(kivo_execute(validate, strlen(validate)), "KIVO_VALIDATION");
    ok &= contains(kivo_read("x = \"a\\nb\"", 10), "\"native\"");
    ok &= kivo_execute(NULL, 0) == NULL;
    kivo_free(NULL);
    return ok ? 0 : 1;
}
