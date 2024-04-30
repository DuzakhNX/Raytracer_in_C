##
## EPITECH PROJECT, 2024
## Raytracer
## File description:
## Makefile
##

HEADERS	=	$(shell ./Tools/HeaderDirList.sh .)

ALL_CPP	=	$(shell find . -type f -name '*.cpp')

PROG_NAME	=	raytracer

all:
	g++ $(HEADERS) $(ALL_CPP) -o $(PROG_NAME)

clean:
	find Raytracer/ -type f -name '*~'
	find Raytracer/ -type f -name '*#'
	find Raytracer/ -type f -name '*#'

fclean: clean
	rm $(BIN_NAME)

re: fclean all

buildtest:
	g++ $(HEADERS) $(ALL_CPP) -o ./buildtest
	echo "Successful Repository Build Attempt"
	rm "./buildtest"
