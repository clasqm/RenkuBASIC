#!/bin/sh
mkdir -p ~/Desktop/RenkuBASIC_documentation/manual-fr/stdlib/
cd ~/Nextcloud2/development/RenkuBASIC/Documentation/manual-fr
for i in *.md; do
	html_name="/boot/home/Desktop/RenkuBASIC_documentation/manual-fr/$(basename -s .md $i).html"
	echo "Creating $html_name"
	multimarkdown -t html -f -o $html_name $i
	mimeset $html_name
done
cd /boot/home/Nextcloud2/development/RenkuBASIC/Documentation/manual-fr/stdlib
for i in stdlib_*.md; do
	html_name="/boot/home/Desktop/RenkuBASIC_documentation/manual-fr/stdlib/$(basename -s .md $i).html"
	echo "Creating $html_name"
	multimarkdown -t html -f -o $html_name $i
	mimeset $html_name
done
