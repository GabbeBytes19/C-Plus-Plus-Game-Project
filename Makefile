CXX:=g++
CXXFLAGS:=-std=c++17 -Wall -Wextra -Wpedantic
LIBS:=-lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
OBJS:=State.o player.o gameobjects.o terrain.o main.o Projectiles.o soundmanager.o settings.o

all: play

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $<

play: $(OBJS)
	$(CXX) -o $@ $^ $(LIBS)

clean:
	rm -f *.o play

