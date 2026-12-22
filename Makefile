main1:
	gcc main1.c hash.c -o out/main1 && ./out/main1

test1:
	gcc test1.c hash.c -o out/test1 && ./out/test1 && rm -rf ./out/test1

main2:
	gcc main2.c closedhash.c linkedlist.c -o out/main2 && ./out/main2

test2:
	gcc test2.c closedhash.c linkedlist.c -o out/test2 && ./out/test2 && rm -rf ./out/test2

main3:
	gcc main3.c bst.c -o out/main3 && ./out/main3

test3:
	gcc test3.c bst.c -o out/test3 && ./out/test3 && rm -rf ./out/test3

.PHONY: main1 test1 main2 test2 main3 test3
