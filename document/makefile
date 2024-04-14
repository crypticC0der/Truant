main:
	cat thesis.tex | sed 's/\\autocite/\\cite/g' | sed 's/\\end{document}/\\printbibliography\n\\end{document}/'  | sed 's/\\addbibresource{thesis.bib}/\\addbibresource{thesis.bib}\\makeatletter\n\\renewcommand\\paragraph{\\@startsection{paragraph}{4}{\\z@}%\n% display heading, like subsubsection\n                                     {-3.25ex\\@plus -1ex \\@minus -.2ex}%\n                                     {1.5ex \\@plus .2ex}%\n                                     {\\normalfont\\normalsize\\bfseries}}\n \\setcounter{secnumdepth}{4}\n\\makeatother\n/' > .thesis.tex
	mv .thesis.tex thesis.tex
	pdflatex thesis
	biber thesis
	pdflatex thesis
	pdflatex thesis
