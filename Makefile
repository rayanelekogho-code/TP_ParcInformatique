CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
OBJ = $(patsubst %.cpp,%.o,$(wildcard *.cpp))

gestion_parc: $(OBJ)
	$(CXX) $(OBJ) -o $@

$(OBJ): *.h

clean:
	$(RM) *.o gestion_parc
