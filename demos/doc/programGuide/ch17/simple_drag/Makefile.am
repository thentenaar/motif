MAINTAINERCLEANFILES = Makefile.in
EXTRA_DIST           = README

bindir  = ${prefix}/share/motif/demos/ch17/simple_drag
datadir = ${prefix}/share/motif/demos/ch17/simple_drag
mandir  = ${prefix}/share/motif/demos/ch17/simple_drag

data_DATA         = $(simple_drag_SOURCES) $(EXTRA_DIST)
man_MANS          = simple_drag.man
bin_PROGRAMS      = simple_drag
AM_CPPFLAGS       = -I$(top_srcdir)/demos/lib $(X_CFLAGS) -I$(top_srcdir)/lib
simple_drag_LDADD = $(top_builddir)/demos/lib/Xmd/libXmd.la \
                    $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

