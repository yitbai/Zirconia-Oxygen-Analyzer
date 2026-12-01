# 主机侧单测（不需要 STM32 工具链，用系统 gcc/cc 即可）
#
#   make        # 编译
#   make test   # 编译并运行
#   make clean
#
# 只链接三个不依赖 HAL 的模块，因此可以在 PC 上直接验证算法。

CC     ?= cc
CFLAGS ?= -std=c11 -O1 -g -Wall -Wextra -Werror
INC    := -I../../App/Inc

APP_SRC := ../../App/Src/o2_calc.c \
           ../../App/Src/digital_filter.c \
           ../../App/Src/pid.c

TESTS   := main.c test_o2_calc.c test_digital_filter.c test_pid.c
BIN     := build/host_tests

.PHONY: all test clean

all: $(BIN)

$(BIN): $(APP_SRC) $(TESTS) test_util.h
	@mkdir -p build
	$(CC) $(CFLAGS) $(INC) $(APP_SRC) $(TESTS) -lm -o $@

test: $(BIN)
	./$(BIN)

clean:
	rm -rf build
