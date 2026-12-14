MAINTAINERCLEANFILES = Makefile.in

bindir  = ${prefix}/share/motif/demos/Tree
datadir = ${prefix}/share/motif/demos/Tree

data_DATA        = $(tree_SOURCES)
bin_PROGRAMS     = tree
tree_SOURCES     = bxutil-c.c tree.c
AM_CPPFLAGS      = $(X_CFLAGS) -I.. -I$(top_srcdir)/lib
tree_LDADD       = $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

