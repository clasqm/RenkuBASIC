#!/bin/sh
mkdir -p ~/Desktop/RenkuBASIC_documentation/manual-en/stdlib/imgs
mkdir -p ~/Desktop/RenkuBASIC_documentation/manual-images
mkdir -p ~/Desktop/RenkuBASIC_documentation/
cp -f ~/Nextcloud2/development/RenkuBASIC/Documentation/manual-images/*.png ~/Desktop/RenkuBASIC_documentation/manual-images/
cp -f ~/Nextcloud2/development/RenkuBASIC/Documentation/stdlib-images/*.png ~/Desktop/RenkuBASIC_documentation/manual-en/stdlib/imgs/
cd ~/Nextcloud2/development/RenkuBASIC/libs
for i in stdlib*.yab; do
	md_name="/boot/home/Nextcloud2/development/RenkuBASIC/Documentation/manual-en/stdlib/$(basename -s .yab $i).md"
	renkubasic -doc $i > $md_name
done
cd ~/Nextcloud2/development/RenkuBASIC/Documentation/manual-en
for i in *.md; do
	html_name="/boot/home/Desktop/RenkuBASIC_documentation/manual-en/$(basename -s .md $i).html"
	echo "Creating $html_name"
	multimarkdown -t html -f -o $html_name $i
	mimeset $html_name
done
cd /boot/home/Nextcloud2/development/RenkuBASIC/Documentation/manual-en/stdlib
for i in stdlib_*.md; do
	html_name="/boot/home/Desktop/RenkuBASIC_documentation/manual-en/stdlib/$(basename -s .md $i).html"
	echo "Creating $html_name"
	multimarkdown -t html -f -o $html_name $i
	mimeset $html_name
done
