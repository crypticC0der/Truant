main:
	cat thesis.tex | sed 's/\\autocite/\\cite/g' | sed 's/\\end{document}/\\printbibliography\n\\end{document}/' > .thesis.tex
	mv .thesis.tex thesis.tex
	pdflatex thesis
	biber thesis
	pdflatex thesis
	pdflatex thesis
