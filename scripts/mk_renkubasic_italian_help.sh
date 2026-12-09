#!/bin/sh
mkdir -p ~/Desktop/RenkuBASIC_documentation/manual-it/stdlib/imgs
mkdir -p ~/Desktop/RenkuBASIC_documentation/manual-images
mkdir -p ~/Desktop/RenkuBASIC_documentation/
cp -f ~/Nextcloud2/development/RenkuBASIC/Documentation/manual-images/*.png ~/Desktop/RenkuBASIC_documentation/manual-images/
cp -f ~/Nextcloud2/development/RenkuBASIC/Documentation/stdlib-images/*.png ~/Desktop/RenkuBASIC_documentation/manual-it/stdlib/imgs/
cd ~/Nextcloud2/development/RenkuBASIC/libs
for i in stdlib*.yab; do
	md_name="/boot/home/Nextcloud2/development/RenkuBASIC/Documentation/manual-it/stdlib/$(basename -s .yab $i).md"
	renkubasic -doc $i > $md_name
done
cd ~/Nextcloud2/development/RenkuBASIC/Documentation/manual-it
for i in *.md; do
	html_name="/boot/home/Desktop/RenkuBASIC_documentation/manual-it/$(basename -s .md $i).html"
	echo "Creating $html_name"
	multimarkdown -t html -f -o $html_name $i
	mimeset $html_name
done
cd /boot/home/Nextcloud2/development/RenkuBASIC/Documentation/manual-it/stdlib
for i in stdlib_*.md; do
	html_name="/boot/home/Desktop/RenkuBASIC_documentation/manual-it/stdlib/$(basename -s .md $i).html"
	echo "Creating $html_name"
	multimarkdown -t html -f -o $html_name $i
	mimeset $html_name
done
