a.out: main.c apc.c add.c sub.c mul.c div.c sign.c apc.h
	gcc main.c apc.c add.c sub.c mul.c div.c sign.c -o a.out

clean:
	rm -f a.out
