MAINTAINERCLEANFILES = Makefile.in
EXTRA_DIST           = README

bindir  = ${prefix}/share/motif/demos/ch16/UTMXmText
datadir = ${prefix}/share/motif/demos/ch16/UTMXmText
mandir  = ${prefix}/share/motif/demos/ch16/UTMXmText

data_DATA         = $(UTMXmText_SOURCES) $(EXTRA_DIST)
man_MANS          = UTMXmText.man
bin_PROGRAMS      = UTMXmText
UTMXmText_SOURCES = UTMXmText.c
AM_CPPFLAGS       = -I$(top_srcdir)/demos/lib $(X_CFLAGS) -I$(top_srcdir)/lib
UTMXmText_LDADD   = $(top_builddir)/demos/lib/Xmd/libXmd.la \
                    $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

