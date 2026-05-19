PREFIX = /usr/local

install:
	mkdir -p $(PREFIX)/include $(PREFIX)/share/man/man3
	cp logutils.h $(PREFIX)/include/
	cp logutils.3 $(PREFIX)/share/man/man3/

uninstall:
	rm -f $(PREFIX)/include/logutils.h
	rm -f $(PREFIX)/share/man/man3/logutils.3