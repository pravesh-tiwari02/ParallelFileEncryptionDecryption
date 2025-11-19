CXX = g++
CXXFLAGS = -std=gnu++17 -g -Wall -I. -Isrc/app/encryptDecrypt -Isrc/app/fileHandling -Isrc/app/processes

MAIN_TARGET = encrypt_decrypt
CRYPTION_TARGET = cryption
DECRYPT_ALL_TARGET = decrypt_all
ENCRYPT_ALL_TARGET = encrypt_all

MAIN_SRC = main.cpp \
           src/app/processes/ProcessManagement.cpp \
           src/app/fileHandling/IO.cpp \
           src/app/fileHandling/ReadEnv.cpp \
           src/app/encryptDecrypt/Cryption.cpp

CRYPTION_SRC = src/app/encryptDecrypt/CryptionMain.cpp \
               src/app/encryptDecrypt/Cryption.cpp \
               src/app/fileHandling/IO.cpp \
               src/app/fileHandling/ReadEnv.cpp

DECRYPT_ALL_SRC = decrypt_all.cpp \
                  src/app/processes/ProcessManagement.cpp \
                  src/app/fileHandling/IO.cpp \
                  src/app/fileHandling/ReadEnv.cpp \
                  src/app/encryptDecrypt/Cryption.cpp

ENCRYPT_ALL_SRC = encrypt_all.cpp \
                  src/app/processes/ProcessManagement.cpp \
                  src/app/fileHandling/IO.cpp \
                  src/app/fileHandling/ReadEnv.cpp \
                  src/app/encryptDecrypt/Cryption.cpp

MAIN_OBJ = $(MAIN_SRC:.cpp=.o)
CRYPTION_OBJ = $(CRYPTION_SRC:.cpp=.o)
DECRYPT_ALL_OBJ = $(DECRYPT_ALL_SRC:.cpp=.o)
ENCRYPT_ALL_OBJ = $(ENCRYPT_ALL_SRC:.cpp=.o)

all: $(MAIN_TARGET) $(CRYPTION_TARGET) $(DECRYPT_ALL_TARGET) $(ENCRYPT_ALL_TARGET)

$(MAIN_TARGET): $(MAIN_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(CRYPTION_TARGET): $(CRYPTION_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(DECRYPT_ALL_TARGET): $(DECRYPT_ALL_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(ENCRYPT_ALL_TARGET): $(ENCRYPT_ALL_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(MAIN_OBJ) $(CRYPTION_OBJ) $(DECRYPT_ALL_OBJ) $(ENCRYPT_ALL_OBJ) $(MAIN_TARGET) $(CRYPTION_TARGET) $(DECRYPT_ALL_TARGET) $(ENCRYPT_ALL_TARGET)

.PHONY: clean all