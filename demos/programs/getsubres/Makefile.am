MAINTAINERCLEANFILES = Makefile.in
EXTRA_DIST           = README getsubres.help

bindir  = ${prefix}/share/motif/demos/getsubres
datadir = ${prefix}/share/motif/demos/getsubres
mandir  = ${prefix}/share/motif/demos/getsubres

data_DATA        = $(getsubres_SOURCES) $(EXTRA_DIST)
man_MANS         = getsubres.man
bin_PROGRAMS     = getsubres
AM_CPPFLAGS      = -I$(top_srcdir)/demos/lib $(X_CFLAGS) -I$(top_srcdir)/lib
getsubres_LDADD  = $(top_builddir)/demos/lib/Xmd/libXmd.la \
                   $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

