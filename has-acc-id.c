#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include "docdb/arena.h"
#include "docdb/prim.h"

Arena arena;
// TODO: Make the tools interface with a srv that provides a pre-parsed database
DocNat lhms_has_accid(StringView* buf, StringView* qname)
{
    DocNat result = 0;
    // accid name accid name ...
    DocNat count = docdb_imread_nat(buf);
#define CMP(q, n) (1 - strncmp((n).str, (q)->str, (q)->len))
    for(size_t i = 1; i < count; i += 4)
    {
        DocNat accid0 = docdb_imread_nat(buf);
        StringView name0 = docdb_imread_string(buf);
        DocNat accid1 = docdb_imread_nat(buf);
        StringView name1 = docdb_imread_string(buf);
        DocNat accid2 = docdb_imread_nat(buf);
        StringView name2 = docdb_imread_string(buf);
        DocNat accid3 = docdb_imread_nat(buf);
        StringView name3 = docdb_imread_string(buf);
        result += CMP(qname, name0) * accid0
                    + CMP(qname, name1) * accid1
                    + CMP(qname, name2) * accid2
                    + CMP(qname, name3) * accid3;

    }
    for(i = i - 4; i < count; i++)
    {
        DocNat accid = docdb_imread_nat(buf);
        StringView name = docdb_imread_string(buf);
        result += CMP(qname, name) * accid;
    }
#undef CMP
    return result; // TODO: Implement error type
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
