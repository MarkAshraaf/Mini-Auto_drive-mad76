#!/usr/bin/env bash
# publish doc dirs as markdown to mad76 git repo

dirs="README install teachlinux teachadjust teachrace teachpython teachmad76io teachros teachsql teachmatlab"
to="/home/traenkle/src/mad76"

pushd
root="$( dirname -- $( readlink -f -- "$0" ) )"
for d in $dirs; do
    dir="$root/$d"
    echo "cd $dir"
    cd $dir

    echo "switchlatexmode.sh $d.tex handout"
    ../switchlatexmode.sh $d.tex handout
    echo "pdflatex $d.tex ..."
    pdflatex $d.tex
    biber $d
    pdflatex $d.tex

    echo "pandoc --filter=pandoc-citeproc -M csl=../lib/ieee.csl -M link-citations=true -M reference-section-title=References -f latex -t markdown_mmd -s $d.tex -o $d.md"
    pandoc --filter=pandoc-citeproc -M csl=../lib/ieee.csl -M link-citations=true -M reference-section-title=References -f latex -t markdown_mmd -s $d.tex -o $d.md # -t gfm
    sed -i -e 's/ \$\$/\n\n\$\$\n/g' -e 's/\}\$\$/\}\n\$\$\n/g' -e 's/^2$//g' $d.md

    echo "switchlatexmode.sh $d.tex slides"
    ../switchlatexmode.sh $d.tex slides
    echo "pdflatex $d.tex ..."
    pdflatex $d.tex
    biber $d
    pdflatex $d.tex

    todir="$to"
    if [ "$d" != "README" ]; then
	todir="$todir/doc/$d"
    fi
    echo "rsync -v --progress *.{md,png,jpg,pdf} $todir"
    rsync -v --progress *.{md,png,jpg,pdf} $todir
done
popd
