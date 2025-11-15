all: clases forks
	java -cp . L3.Main 1
	
clases: 
	javac L3/*.java
	
forks: 
	java -cp . L3.Main 0 
	
run: forks
	java -cp . L3.Main 1

clean: 
	rm -f L3/Caso/code*

clean-all: clean
	rm -f L3/*.class
	rm -f L3/*Results.txt
