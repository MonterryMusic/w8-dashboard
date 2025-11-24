all:
	echo "Compiling"
	gcc w8-screen.c -o test `pkg-config --cflags --libs xcb`
	gcc w8-screen-cairo.c -o cairo-test  `pkg-config --cflags --libs cairo` -lX11
	gcc w8-screeen-new-cairo.c -o new-cairo  `pkg-config --cflags --libs cairo xcb` -lX11

