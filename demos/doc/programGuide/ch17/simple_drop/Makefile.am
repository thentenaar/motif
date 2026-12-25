MAINTAINERCLEANFILES = Makefile.in
EXTRA_DIST           = README

bindir  = ${prefix}/share/motif/demos/ch17/simple_drop
datadir = ${prefix}/share/motif/demos/ch17/simple_drop
mandir  = ${prefix}/share/motif/demos/ch17/simple_drop

data_DATA         = simple_drop.c $(EXTRA_DIST)
man_MANS          = simple_drop.man
bin_PROGRAMS      = simple_drop
AM_CPPFLAGS       = -I$(top_srcdir)/demos/lib $(X_CFLAGS) -I$(top_srcdir)/lib
simple_drop_LDADD = $(top_builddir)/demos/lib/Xmd/libXmd.la \
                    $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

