CC = clang
CFLAGS = -std=c17 -Wall -Wextra -g -I.
LDFLAGS = -lsqlite3
SIZE = size

BUILD_DIR = build
TARGET = $(BUILD_DIR)/server
CONFIG_FILE = $(BUILD_DIR)/config.ini

SRCS = main.c config.c
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)

all: $(TARGET) $(CONFIG_FILE)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)
	@echo "--- Binary size ---"
	@ls -lh "$@" | awk '{print "File size: " $$5 " (" $$9 ")"}'
	@$(SIZE) "$@"

$(CONFIG_FILE): | $(BUILD_DIR)
	@if [ ! -f "$(CONFIG_FILE)" ]; then \
		printf '%s\n' \
			'# Web server settings' \
			'port = 8080' \
			'bind_addr = 0.0.0.0' \
			'doc_root = ./public' \
			'db_path = ./app.db' \
			'backlog = 128' \
			> "$(CONFIG_FILE)"; \
		echo "Created default $(CONFIG_FILE)"; \
	fi

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
