MAINTAINERCLEANFILES = Makefile.in

bindir  = ${prefix}/share/motif/demos/dainput
datadir = ${prefix}/share/motif/demos/dainput

data_DATA        = $(dainput_SOURCES)
bin_PROGRAMS     = dainput
dainput_SOURCES  = dainput.c dainput_dlg.c dainput_ui.c
AM_CPPFLAGS      = $(X_CFLAGS) -I$(top_srcdir)/lib
dainput_LDADD    = $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

