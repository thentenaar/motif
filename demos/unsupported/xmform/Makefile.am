MAINTAINERCLEANFILES = Makefile.in

bindir  = ${prefix}/share/motif/demos/xmform
datadir = ${prefix}/share/motif/demos/xmform

data_DATA        = xmform.c
bin_PROGRAMS     = xmform
AM_CPPFLAGS      = $(X_CFLAGS) -I$(top_srcdir)/lib
xmform_LDADD     = $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

