MAINTAINERCLEANFILES = Makefile.in
EXTRA_DIST           = README

bindir  = ${prefix}/share/motif/demos/ch08/container
datadir = ${prefix}/share/motif/demos/ch08/container
mandir  = ${prefix}/share/motif/demos/ch08/container

data_DATA         = $(container_SOURCES) $(EXTRA_DIST)
man_MANS          = container.man
bin_PROGRAMS      = container
container_SOURCES = container.c  interface.c

AM_CPPFLAGS       = -I$(top_srcdir)/demos/lib $(X_CFLAGS) -I$(top_srcdir)/lib
container_LDADD   = $(top_builddir)/demos/lib/Xmd/libXmd.la \
                    $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

