#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include "docdb/arena.h"
#include "docdb/prim.h"

Arena arena;
// TODO: Make the tools interface with a srv that provides a pre-parsed database
DocNat lhms_has_accid(StringView* buf, StringView* qname)
{
    // accid name accid name ...
    DocNat count = docdb_imread_nat(buf);
    for(size_t i = 0; i < count; i++)
    {
        DocNat accid = docdb_imread_nat(buf);
        StringView name = docdb_imread_string(buf);
        if(strncmp(name.str, qname->str, qname->len) == 0)
            return accid;
    }
    return -1; // TODO: Implement error type
}


int main(int argc, char** argv)
{
    arena = arena_init(1, 1024);
    StringView file = arena_fmap(&arena, "2029-03.lhms", "rb");
    printf("file: %.*s\n", file.len, file.str);
    if(argc < 2)
    {
        puts("No arguments found! Exiting...\n");
        exit(1);
    }
    StringView acc_name;
    acc_name.str = argv[1];
    acc_name.len = strlen(argv[1]);
    printf("%ld\n", lhms_has_accid(&file, &acc_name));
    return 0;
}
