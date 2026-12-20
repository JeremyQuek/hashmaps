hash:
	gcc main.c hash.c -o out/main && ./out/main 

test:
	gcc test.c hash.c -o out/test && ./out/test && rm -rf ./out/test

hash2:
	gcc closedhash.c linkedlist.c -o out/main2 && ./out/main2 

test2:
	gcc test2.c closedhash.c linkedlist.c  -o out/test2 && ./out/test2 && rm -rf ./out/test2