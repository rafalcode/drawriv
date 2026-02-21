CC=gcc
CPP=g++
CFLAGS=-g -Wall
SPECLIBS=-lcairo -lm
CJPGLIBS=-lm -lcairo -lcairo_jpg -ljpeg # cairp +jpg libs
SPECINC=-I/home/nutria/mylocal/include
SPECINC2=-I/usr/include/cairo
SPECINC3=-I/usr/include/cairo -I/usr/include/freetype2 -I/usr/include/libpng16 -I/usr/include/pixman-1
EXECUTABLES=riv00 riv0 riv1

# the basic sine wave allowing for changes in frequency
riv00: riv00.cpp
	${CPP} ${CFLAGS} -o $@ $^ ${SPECINC3} ${SPECLIBS}
riv01: riv01.cpp
	${CPP} ${CFLAGS} -o $@ $^ ${SPECINC3} ${SPECLIBS}
# incorporate angles of direction
riv0: riv0.cpp
	${CPP} ${CFLAGS} -o $@ $^ ${SPECINC3} ${SPECLIBS}
riv1: riv1.cpp
	${CPP} ${CFLAGS} -o $@ $^ ${SPECINC3} ${SPECLIBS}

.PHONY: clean

clean:
	rm -f ${EXECUTABLES}
