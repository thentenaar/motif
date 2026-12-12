MAINTAINERCLEANFILES = Makefile.in
EXTRA_DIST           = XmdAirport.ad README

bindir  = ${prefix}/share/motif/demos/airport
datadir = ${prefix}/share/motif/demos/airport

data_DATA        = $(airport_SOURCES) $(EXTRA_DIST)
bin_PROGRAMS     = airport
noinst_HEADERS   = airport.h dragsource.h dropsite.h main.h
airport_SOURCES  = main.c dragsource.c dropsite.c
AM_CPPFLAGS      = $(X_CFLAGS) -I$(top_srcdir)/lib
airport_LDADD    = $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

