MAINTAINERCLEANFILES = Makefile.in
EXTRA_DIST           = README

bindir  = ${prefix}/share/motif/demos/autopopups
datadir = ${prefix}/share/motif/demos/autopopups
mandir  = ${prefix}/share/motif/demos/autopopups

data_DATA        = $(autopopups_SOURCES) $(EXTRA_DIST)
man_MANS         = autopopups.man
bin_PROGRAMS     = autopopups
AM_CPPFLAGS      = $(X_CFLAGS) -I$(top_srcdir)/lib
autopopups_LDADD = $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

