#include "kivo.h"
#include <stdio.h>
#include <string.h>

static int check(char *out,const char *needle) {
    int ok=out && strstr(out,needle)!=NULL;
    if(!ok) fprintf(stderr,"Expected %s, got %s\n",needle,out?out:"NULL");
    kivo_free(out);
    return ok;
}
int main(void) {
    int ok=1;
    const char *source="namespace p = \"urn:example\"\ndefine x = 0xff\np:value = $x";
    const char *valid="{\"operation\":\"validate\",\"source\":\"port = 80\","
      "\"schemas\":[{\"format\":\"kivo\",\"inline\":\"properties = {port = {type = \\\"integer\\\"}}\"}]}";
    const char *invalid="{\"operation\":\"validate\",\"source\":\"port = 80\","
      "\"schemas\":[{\"format\":\"json\",\"inline\":{\"properties\":{\"port\":{\"type\":\"string\"}}}}],"
      "\"mapping\":{\"profile\":\"json-compatible\"}}";
    const char *denied="import \"secret\" as s\nx = $s:value";
    const char *allowed="{\"operation\":\"read\",\"source\":\"import \\\"x\\\" as m\\ny = $m:a\","
      "\"authority\":{\"imports\":[\"x.kivo\"]},\"resources\":[{\"kind\":\"import\","
      "\"identity\":\"x.kivo\",\"content\":\"pub define a = 42\"}]}";
    ok &= check(kivo_canonical(source,strlen(source)),"ns1:value = 255");
    ok &= check(kivo_execute(valid,strlen(valid)),"\"native\"");
    ok &= check(kivo_execute(invalid,strlen(invalid)),"KIVO_VALIDATION");
    ok &= check(kivo_read(denied,strlen(denied)),"KIVO_AUTHORITY");
    ok &= check(kivo_execute(allowed,strlen(allowed)),"\"42\"");
    ok &= check(kivo_read("\xff",1),"KIVO_SYNTAX");
    ok &= check(kivo_format("a=[1,2]",7,"compact"),"\"text\"");
    ok &= check(kivo_read("\"\\u0000\"",8),"\\u0000");
    {
        char input[]="port = 80";
        char *diagnostics=NULL;
        kivo_document *doc=kivo_document_read(input,strlen(input),&diagnostics);
        const kivo_value *root=kivo_document_root(doc);
        const kivo_value *port=kivo_property_at(root,0,NULL);
        kivo_slice value;
        memset(input,0,sizeof(input));
        value=kivo_value_text(port);
        ok &= doc && !diagnostics && kivo_value_type(root)==KIVO_OBJECT &&
              kivo_value_type(port)==KIVO_NUMBER && value.length==2 &&
              !memcmp(value.data,"80",2);
        kivo_free(diagnostics);
        kivo_document_free(doc);
    }
    return ok?0:1;
}
