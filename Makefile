CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

STB_FLAGS = -Wno-missing-field-initializers

SRCS = main.cpp \
       core/Pixel.cpp \
       core/Image.cpp \
       managers/CustomerManager.cpp \
       managers/CatalogManager.cpp \
       managers/SessionManager.cpp \
       session/FilterSession.cpp \
       filters/Grayscale.cpp \
       filters/Invert.cpp \
       filters/Brightness.cpp \
       filters/BoxBlur.cpp \
       filters/Contrast.cpp \
       filters/RedChannel.cpp \
       filters/GreenChannel.cpp \
       filters/BlueChannel.cpp \
       filters/FlipHorizontal.cpp \
       filters/FlipVertical.cpp \
       users/User.cpp \
       users/Customer.cpp \
       users/Admin.cpp \
       users/CustomerUser.cpp

OBJS = $(SRCS:.cpp=.o)

TARGET = FilterStudio

# Detect OS for output binary name
ifeq ($(OS),Windows_NT)
    TARGET_BIN = $(TARGET).exe
else
    TARGET_BIN = $(TARGET)
endif

.PHONY: all clean

all: $(TARGET_BIN)

# ImageManager gets special flags to suppress stb warnings
managers/ImageManager.o: managers/ImageManager.cpp
	$(CXX) $(CXXFLAGS) $(STB_FLAGS) -c $< -o $@

# Generic rule for all other .cpp files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Link
$(TARGET_BIN): managers/ImageManager.o $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET_BIN) managers/ImageManager.o $(OBJS)

clean:
ifeq ($(OS),Windows_NT)
	del /F /Q $(TARGET_BIN) $(subst /,\,$(OBJS)) managers\ImageManager.o 2>nul || true
else
	rm -f $(TARGET_BIN) $(OBJS) managers/ImageManager.o
endif
