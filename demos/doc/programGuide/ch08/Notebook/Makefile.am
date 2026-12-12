MAINTAINERCLEANFILES = Makefile.in
EXTRA_DIST           = README

bindir  = ${prefix}/share/motif/demos/ch08/notebook
datadir = ${prefix}/share/motif/demos/ch08/notebook
mandir  = ${prefix}/share/motif/demos/ch08/notebook

data_DATA         = $(notebook_SOURCES) $(EXTRA_DIST)
man_MANS          = notebook.man
bin_PROGRAMS      = notebook
notebook_SOURCES  = interface.c notebook.c
AM_CPPFLAGS       = -I$(top_srcdir)/demos/lib $(X_CFLAGS) -I$(top_srcdir)/lib
notebook_LDADD    = $(top_builddir)/demos/lib/Xmd/libXmd.la \
                    $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

