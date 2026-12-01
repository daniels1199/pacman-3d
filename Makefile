cc = g++
src = src/main.cpp
out = bin/pacman3d
libs = -lGL -lGLU -lglut

all:
	${cc} ${src} -o ${out} ${libs}
clean:
	rm -rf ${out}
