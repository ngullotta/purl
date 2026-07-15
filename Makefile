CC ?= gcc
CFLAGS ?= -Wall -Wextra -pedantic -std=c11 -O2 -fPIE
LDFLAGS ?= -pie

CURL_CFLAGS := $(shell pkg-config --cflags libcurl)
CURL_LIBS := $(shell pkg-config --libs libcurl)

CFLAGS += $(CURL_CFLAGS)
LDLIBS += $(CURL_LIBS)

TARGET = purl
SRC = purl.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f $(TARGET)