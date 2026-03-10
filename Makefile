TARGET = exprtool
SRCS = $(wildcard src/*.c)
OBJS = $(patsubst src/%.c,obj/%.o,$(SRCS))
CFLAGS = -g -lm

all:$(TARGET)

$(TARGET):$(OBJS)
	gcc $(CFLAGS) $^ -o $@

obj/%.o:src/%.c
	@mkdir -p obj
	gcc $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(TARGET) obj