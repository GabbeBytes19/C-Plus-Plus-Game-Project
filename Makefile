CXX:=g++
CXXFLAGS:=-std=c++17 -Wall -Wextra -Wpedantic
LIBS:=-lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
OBJS:=State.o player.o gameobjects.o terrain.o main.o Projectiles.o soundmanager.o settings.o

all: game

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $<

game: $(OBJS)
	$(CXX) -o $@ $^ $(LIBS)

clean:
	rm -f *.o game

