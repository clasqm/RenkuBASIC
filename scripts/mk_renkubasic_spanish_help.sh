#!/bin/sh
mkdir -p ~/Desktop/RenkuBASIC_documentation/manual-es/stdlib/
cd ~/Nextcloud2/development/RenkuBASIC/Documentation/manual-es
for i in *.md; do
	html_name="/boot/home/Desktop/RenkuBASIC_documentation/manual-es/$(basename -s .md $i).html"
	echo "Creating $html_name"
	multimarkdown -t html -f -o $html_name $i
	mimeset $html_name
done
cd /boot/home/Nextcloud2/development/RenkuBASIC/Documentation/manual-es/stdlib
for i in stdlib_*.md; do
	html_name="/boot/home/Desktop/RenkuBASIC_documentation/manual-es/stdlib/$(basename -s .md $i).html"
	echo "Creating $html_name"
	multimarkdown -t html -f -o $html_name $i
	mimeset $html_name
done
