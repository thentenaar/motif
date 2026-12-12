MAINTAINERCLEANFILES = Makefile.in
EXTRA_DIST           = README

bindir  = ${prefix}/share/motif/demos/Exm/simple_app
datadir = ${prefix}/share/motif/demos/Exm/simple_app
mandir  = ${prefix}/share/motif/demos/Exm/simple_app

data_DATA        = simpleDemo.c $(EXTRA_DIST)
man_MANS         = simpleDemo.man
bin_PROGRAMS     = simpleDemo
AM_CPPFLAGS      = -I$(top_srcdir)/demos/lib $(X_CFLAGS) -I$(top_srcdir)/lib
simpleDemo_LDADD = $(top_builddir)/demos/lib/Exm/libExm.a \
                   $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

