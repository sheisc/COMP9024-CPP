####################################################################################
# 				How to Use
# 
# (1) Build the project
#   make
# (2) Run the executable
#   ./main
# (3) Clean the project
#   make clean
#
# If you want to know more about makefile, please refer to:
#
#    https://www.gnu.org/software/make/manual/html_node/Rule-Syntax.html
#
# You can reuse this Makefile in different assignments/projects in COMP9024.
# To be simple, please put your *.cpp and *.hpp in the src directory.
#
#                                                                 COMP9024
####################################################################################
PROJ_ROOT_PATH = $(shell pwd)

TARGET_EXE = main
BUILD_DIR = build

CPP_SRC_FILES = $(shell find ./src -name "*.cpp")
H_SRC_FILES = $(shell find ./src -name "*.hpp")

# src/*.cpp  --->  src/*.o ---> build/*.o
TMP_OBJ_FILES = $(CPP_SRC_FILES:.cpp=.o)
OBJ_FILES_IN_BUILD =$(subst src/,$(BUILD_DIR)/,$(TMP_OBJ_FILES))


CXX = g++
#CFLAGS = -m32 -g -no-pie --save-temps -I $(PROJ_ROOT_PATH)/src
#CFLAGS = -g -no-pie --save-temps -I $(PROJ_ROOT_PATH)/src 
#CFLAGS = -no-pie --save-temps -fno-asynchronous-unwind-tables -I $(PROJ_ROOT_PATH)/src 
# OurPrintf32_V3() only works on a 32-bit x86 system (-m32).
# If the 32-bit C++ libraries (e.g., g++-multilib) are not installed, we fall back to a 64-bit build
# without ON_A_32_BIT_SYSTEM (i.e., OurPrintf32_V3() is not compiled).
M32_SUPPORTED = $(shell echo 'int main() { return 0; }' | $(CXX) -m32 -x c++ - -o /dev/null 2>/dev/null && echo yes)
ifeq ($(M32_SUPPORTED),yes)
CXXFLAGS = -std=c++17 -g -Wall -D ON_A_32_BIT_SYSTEM -m32 -I $(PROJ_ROOT_PATH)/src
else
CXXFLAGS = -std=c++17 -g -Wall -I $(PROJ_ROOT_PATH)/src
endif

# create a directory  
$(shell mkdir -p $(BUILD_DIR))

# the default target
all: 
	make $(TARGET_EXE)

# generate the target, which depends on the "build/*.o" files
$(TARGET_EXE):  $(OBJ_FILES_IN_BUILD) 	
	$(CXX) $(CXXFLAGS) -o $(TARGET_EXE) $(OBJ_FILES_IN_BUILD)

# How to generate a "build/*.o" from a "src/*.cpp"
# To generate prerequisites automatically, please see COMP9024/C/HowToMake/Makefile.V2
# https://www.gnu.org/software/make/manual/html_node/Automatic-Prerequisites.html
$(BUILD_DIR)/%.o: src/%.cpp $(H_SRC_FILES)
	@mkdir -p $(shell dirname $@)
	${CXX} ${CXXFLAGS} -c $< -o $@

# clean all the files generated	
clean:
	rm -rf $(TARGET_EXE) $(BUILD_DIR) 
	find . -name "*.o" | xargs rm -f
	find . -name "*.s" | xargs rm -f
	find . -name "*.i" | xargs rm -f
	find . -name "*.d" | xargs rm -f
	find . -name "*.bc" | xargs rm -f
