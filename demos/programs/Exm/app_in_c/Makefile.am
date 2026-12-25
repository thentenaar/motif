MAINTAINERCLEANFILES = Makefile.in
EXTRA_DIST           = exm_in_c.man

bindir  = ${prefix}/share/motif/demos/Exm/app_in_c
datadir = ${prefix}/share/motif/demos/Exm/app_in_c
mandir  = ${prefix}/share/motif/demos/Exm/app_in_c

man_MANS         = exm_in_c.man
bin_PROGRAMS     = exm_in_c
AM_CPPFLAGS      = -I$(top_srcdir)/demos/lib $(X_CFLAGS) -I$(top_srcdir)/lib
exm_in_c_LDADD   = $(top_builddir)/demos/lib/Exm/libExm.a \
                   $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

