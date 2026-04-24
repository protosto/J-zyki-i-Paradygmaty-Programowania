CC := gcc
CFLAGS := -std=c99 -Wall -Wextra -Wpedantic -fPIC -Iinclude -Ic
BUILD := build

ADA_LIB_NAME := jp_ada
GO_LIB_NAME := jp_go
C_LIB_NAME := jp_c

all: dirs c_lib go_lib
	@echo "Built C and Go libraries. Ada target requires GNAT installed."

dirs:
	mkdir -p $(BUILD)

c_lib: dirs
	$(CC) $(CFLAGS) -c c/jp.c -o $(BUILD)/jp.o
	ar rcs $(BUILD)/lib$(C_LIB_NAME).a $(BUILD)/jp.o
	$(CC) -shared -o $(BUILD)/lib$(C_LIB_NAME).so $(BUILD)/jp.o

go_lib: dirs
	cd go && go build -buildmode=c-archive -o ../$(BUILD)/lib$(GO_LIB_NAME).a jp.go
	cd go && go build -buildmode=c-shared -o ../$(BUILD)/lib$(GO_LIB_NAME).so jp.go

ada_lib: dirs
	gnatmake -c ada/jp_ada.adb
	ar rcs $(BUILD)/lib$(ADA_LIB_NAME).a jp_ada.o
	gcc -shared -o $(BUILD)/lib$(ADA_LIB_NAME).so jp_ada.o

c_wrappers: dirs
	$(CC) $(CFLAGS) -c wrappers/c_to_ada.c -o $(BUILD)/c_to_ada.o
	$(CC) $(CFLAGS) -c wrappers/c_to_go.c -o $(BUILD)/c_to_go.o

c_test: c_lib go_lib ada_lib c_wrappers
	$(CC) $(CFLAGS) tests/test_c.c $(BUILD)/c_to_ada.o $(BUILD)/c_to_go.o \
		-L$(BUILD) -l$(C_LIB_NAME) -l$(ADA_LIB_NAME) -l$(GO_LIB_NAME) \
		-Wl,-rpath,'$$ORIGIN' -o $(BUILD)/test_c

ada_test: c_lib go_lib ada_lib
	gnatmake ada/test_ada.adb -largs -L$(BUILD) -l$(C_LIB_NAME) -l$(ADA_LIB_NAME) -l$(GO_LIB_NAME)
	mv ada/test_ada $(BUILD)/test_ada

go_test: c_lib ada_lib
	cd go && CGO_LDFLAGS="-L../$(BUILD) -ljp_c -ljp_ada" go build -o ../$(BUILD)/test_go test_go.go

python_test: c_lib go_lib ada_lib
	PYTHONPATH=. LD_LIBRARY_PATH=$(BUILD) python3 python/test_python.py

clean:
	rm -rf $(BUILD) *.o *.ali *.so *.a jp_ada.o jp_ada.ali ada/test_ada
