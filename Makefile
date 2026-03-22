CC = gcc
CFLAGS = -Wall -Wextra -O2 -Isrc
LDFLAGS = -lraylib -lm -lpthread -ldl -lrt -lX11

SRCDIR = src
OBJDIR = obj
BINDIR = bin
TARGET = pixel_sim

SOURCES = $(wildcard $(SRCDIR)/*.c $(SRCDIR)/*/*.c)
OBJECTS = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SOURCES))

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJECTS) | $(BINDIR)
	$(CC) $(OBJECTS) -o ./${BINDIR}/$(TARGET) $(LDFLAGS)

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(BINDIR):
	mkdir -p $(BINDIR)

clean:
	rm -rf $(OBJDIR) ${BINDIR}/$(TARGET)

run: all
	./${BINDIR}/$(TARGET)
