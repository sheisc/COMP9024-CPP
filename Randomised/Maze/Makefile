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
#CXXFLAGS = -g -no-pie --save-temps -I $(PROJ_ROOT_PATH)/src
#CXXFLAGS = -no-pie --save-temps -fno-asynchronous-unwind-tables -I $(PROJ_ROOT_PATH)/src 
CXXFLAGS = -std=c++17 -g -Wall -I $(PROJ_ROOT_PATH)/src

# create a directory  
$(shell mkdir -p $(BUILD_DIR))

# the default target
all: 
	make $(TARGET_EXE)
	make CounterLock CounterNoLock AccessImage ASLR

# Extra stand-alone programs (multi-threading with std::thread/std::mutex, cache locality, ASLR)
CounterLock: CounterLock.cpp
	$(CXX) -std=c++17 -g -Wall CounterLock.cpp -o CounterLock -pthread

CounterNoLock: CounterNoLock.cpp
	$(CXX) -std=c++17 -g -Wall CounterNoLock.cpp -o CounterNoLock -pthread

AccessImage: AccessImage.cpp
	$(CXX) -std=c++17 -Wall AccessImage.cpp -o AccessImage

ASLR: ASLR.cpp
	$(CXX) -std=c++17 -Wall ASLR.cpp -o ASLR

# generate the target, which depends on the "build/*.o" files
$(TARGET_EXE):  $(OBJ_FILES_IN_BUILD) 	
	$(CXX) $(CXXFLAGS) -o $(TARGET_EXE) $(OBJ_FILES_IN_BUILD)
	
game:
	python3 MineSweeper.py


# How to generate a "build/*.o" from a "src/*.cpp"
# To generate prerequisites automatically, please see COMP9024/C/HowToMake/Makefile.V2
# https://www.gnu.org/software/make/manual/html_node/Automatic-Prerequisites.html
$(BUILD_DIR)/%.o: src/%.cpp $(H_SRC_FILES)
	@mkdir -p $(shell dirname $@)
	${CXX} ${CXXFLAGS} -c $< -o $@

# clean all the files generated	
clean:
	rm -rf $(TARGET_EXE) CounterLock CounterNoLock AccessImage ASLR $(BUILD_DIR) $(TARGET_EXE).gif
	find . -name "*.o" | xargs rm -f
	find . -name "*.s" | xargs rm -f
	find . -name "*.i" | xargs rm -f
	find . -name "*.d" | xargs rm -f
	find . -name "*.bc" | xargs rm -f
	find ./images -name "*.dot" | xargs rm -f

view:
	find ./images -name "*.png" | sort | xargs feh -g 720x540 &

normalize:
	find ./images -name "*.png" | xargs -I {} convert -resize 720x540\> -gravity center -background white {} {}
	
animation:	
	convert -extent 720x540 -gravity center -background white -delay 30 -loop 0 images/*.png $(TARGET_EXE).gif

