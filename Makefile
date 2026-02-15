# === Compiler and Flags ===
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Iinc -MMD -MP

# === Directories ===
SRC_DIR = src
INC_DIR = inc
OBJ_DIR = obj
BIN_DIR = bin

# === Target executable ===
TARGET = $(BIN_DIR)/AirlineSystem

# === Object files ===
OBJS = \
$(OBJ_DIR)/main.o \
$(OBJ_DIR)/MainProgram.o \
$(OBJ_DIR)/Authentication.o \
$(OBJ_DIR)/Passenger.o \
$(OBJ_DIR)/Administrator.o \
$(OBJ_DIR)/BookingAgent.o \
$(OBJ_DIR)/Flight.o \
$(OBJ_DIR)/Aircraft.o \
$(OBJ_DIR)/CrewMember.o \
$(OBJ_DIR)/FlightStorage.o \
$(OBJ_DIR)/AircraftStorage.o \
$(OBJ_DIR)/CrewStorage.o \
$(OBJ_DIR)/ReservationStorage.o \
$(OBJ_DIR)/UserStorage.o \
$(OBJ_DIR)/PaymentManager.o \
$(OBJ_DIR)/AircraftManagement.o \
$(OBJ_DIR)/FlightManagement.o

# === Auto-generated dependency files ===
DEPS = $(OBJS:.o=.d)

# === Directory creation (cross-platform) ===
ifeq ($(OS),Windows_NT)
    MKDIR_OBJ = if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)
    MKDIR_BIN = if not exist $(BIN_DIR) mkdir $(BIN_DIR)
    RM_RF = rmdir /s /q
else
    MKDIR_OBJ = mkdir -p $(OBJ_DIR)
    MKDIR_BIN = mkdir -p $(BIN_DIR)
    RM_RF = rm -rf
endif

# === Default target ===
build: $(TARGET)

# === Linking step ===
$(TARGET): $(OBJS)
	@$(MKDIR_BIN)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)
	@echo " Build successful!"

# === Compilation rules ===

$(OBJ_DIR)/main.o: main.cpp inc/MainProgram.h inc/Authentication.h
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c main.cpp -o $@

$(OBJ_DIR)/MainProgram.o: src/MainProgram.cpp inc/MainProgram.h \
inc/UserStorage.h inc/FlightStorage.h inc/CrewStorage.h inc/AircraftStorage.h inc/ReservationStorage.h \
inc/User.h inc/Administrator.h inc/BookingAgent.h inc/Passenger.h inc/Authentication.h
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/MainProgram.cpp -o $@

$(OBJ_DIR)/Authentication.o: src/Authentication.cpp inc/Authentication.h inc/UserStorage.h
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/Authentication.cpp -o $@

$(OBJ_DIR)/Passenger.o: src/Passenger.cpp inc/Passenger.h inc/FlightStorage.h inc/ReservationStorage.h inc/BookingFlight.h
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/Passenger.cpp -o $@

$(OBJ_DIR)/Administrator.o: src/Adminstrator.cpp inc/Administrator.h inc/FlightStorage.h inc/AircraftStorage.h inc/CrewStorage.h inc/UserStorage.h inc/FlightManagement.h inc/AircraftManagement.h
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/Adminstrator.cpp -o $@

$(OBJ_DIR)/BookingAgent.o: src/BookingAgent.cpp inc/BookingAgent.h inc/ReservationStorage.h inc/FlightStorage.h inc/UserStorage.h
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/BookingAgent.cpp -o $@

$(OBJ_DIR)/Flight.o: src/Flight.cpp inc/Flight.h inc/Aircraft.h inc/CrewMember.h
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/Flight.cpp -o $@

$(OBJ_DIR)/Aircraft.o: src/Aircraft.cpp inc/Aircraft.h
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/Aircraft.cpp -o $@

$(OBJ_DIR)/CrewMember.o: src/CrewMember.cpp inc/CrewMember.h
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/CrewMember.cpp -o $@

# === Storage files (include json.hpp) ===
$(OBJ_DIR)/FlightStorage.o: src/FlightStorage.cpp inc/FlightStorage.h inc/Flight.h inc/AircraftStorage.h inc/CrewStorage.h inc/json.hpp
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/FlightStorage.cpp -o $@

$(OBJ_DIR)/AircraftStorage.o: src/AircraftStorage.cpp inc/AircraftStorage.h inc/Aircraft.h inc/json.hpp
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/AircraftStorage.cpp -o $@

$(OBJ_DIR)/CrewStorage.o: src/CrewStorage.cpp inc/CrewStorage.h inc/CrewMember.h inc/json.hpp
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/CrewStorage.cpp -o $@

$(OBJ_DIR)/ReservationStorage.o: src/ReservationStorage.cpp inc/ReservationStorage.h inc/Reservation.h inc/FlightStorage.h inc/json.hpp
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/ReservationStorage.cpp -o $@

$(OBJ_DIR)/UserStorage.o: src/UserStorage.cpp inc/UserStorage.h inc/User.h inc/json.hpp inc/FlightStorage.h
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/UserStorage.cpp -o $@

$(OBJ_DIR)/PaymentManager.o: src/PaymentManager.cpp inc/PaymentManager.h
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/PaymentManager.cpp -o $@

# === Management files ===
$(OBJ_DIR)/AircraftManagement.o: src/AircraftManagement.cpp inc/AircraftManagement.h inc/AircraftStorage.h
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/AircraftManagement.cpp -o $@

$(OBJ_DIR)/FlightManagement.o: src/FlightManagement.cpp inc/FlightManagement.h inc/FlightStorage.h inc/AircraftStorage.h inc/CrewStorage.h
	@$(MKDIR_OBJ)
	$(CXX) $(CXXFLAGS) -c src/FlightManagement.cpp -o $@

# === Run the application ===
run: build
	./$(TARGET)

# === Clean up ===
clean:
ifeq ($(OS),Windows_NT)
	@if exist $(OBJ_DIR) $(RM_RF) $(OBJ_DIR)
	@if exist $(BIN_DIR) $(RM_RF) $(BIN_DIR)
else
	$(RM_RF) $(OBJ_DIR) $(BIN_DIR)
endif
	@echo " Cleaned all build files."

# === Include auto-generated dependency files ===
-include $(DEPS)
