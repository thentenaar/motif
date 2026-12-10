
MAINTAINERCLEANFILES = Makefile.in glw.pc
libGLw_la_LDFLAGS    = -version-info @GLW_VERSION@ @NO_UNDEF@
libGLw_la_LIBADD     = ../Xm/libXm.la $(GL_LIBS) $(X_LIBS)
libGLw_la_SOURCES    = GLwDrawA.c GLwMDrawA.c
lib_LTLIBRARIES      = libGLw.la
pkgconfig_DATA       = glw.pc
glwdir               = $(includedir)/GLw
glw_HEADERS          = GLwDrawA.h GLwMDrawA.h GLwDrawAP.h GLwMDrawAP.h
AM_CPPFLAGS          = -I.. $(GL_CFLAGS) $(X_CFLAGS)
