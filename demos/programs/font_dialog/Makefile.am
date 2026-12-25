MAINTAINERCLEANFILES = Makefile.in

bindir  = ${prefix}/share/motif/demos/font_dialog
datadir = ${prefix}/share/motif/demos/font_dialog

data_DATA         = $(font_dialog_SOURCES)
bin_PROGRAMS      = font_dialog
AM_CPPFLAGS       = $(X_CFLAGS) -I$(top_srcdir)/lib
font_dialog_LDADD = $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

