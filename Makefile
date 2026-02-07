CFLAGS = -c -Wall -Wextra -Werror -Iinclude
SRCS = src/mergesort.c src/main.c
OBJS = obj/mergesort.o obj/main.o
name = lab-03_mergesort

all: $(name)

$(name): $(OBJS)
	gcc $(OBJS) -o $@

obj/%.o: src/%.c | obj
	gcc $(CFLAGS) $< -o $@

obj:
	mkdir -p obj

clean:
	rm -rf obj $(name)
