##
## EPITECH PROJECT, 2024
## Raytracer
## File description:
## Makefile
##

PLUGIN_DIR	=	plugins

HEADERS	=	$(shell ./Tools/HeaderDirList.sh .)

ENGINE_DIR	=	$(shell find . -type d -name 'Engine.plugin')

ENGINE_DIR	+=	./Raytracer/main.cpp

ALL_CPP	=	$(shell find $(ENGINE_DIR) -type f -name '*.cpp')

PROG_NAME	=	raytracer

LINKER	=	-lconfig++ 

LINKER	+=	-lsfml-graphics -lsfml-window -lsfml-system

all:
	echo dumpp
	./Tools/PluginManager.sh $(PLUGIN_DIR)
	g++ $(HEADERS) $(LINKER) $(ALL_CPP) -o $(PROG_NAME)

clean:
	find Raytracer/ -type f -name '*~' -delete
	find Raytracer/ -type f -name '*#' -delete

fclean: clean
	rm -f $(PROG_NAME)

re: fclean all

buildtest:
	g++ $(HEADERS) $(ALL_CPP) -o ./buildtest
	echo "Successful Repository Build Attempt"
	rm "./buildtest"
