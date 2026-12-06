Welcome to the 80s and their unbelievable technology! Write a program that behaves
like a crappy awesome phonebook software.

You have to implement two classes:

• PhoneBook
	◦ It has an array of contacts.
	◦ It can store a maximum of 8 contacts. If the user tries to add a 9th contact,
	replace the oldest one by the new one.
	◦ Please note that dynamic allocation is forbidden.

• Contact
	◦ Stands for a phonebook contact.

In your code, the phonebook must be instantiated as an instance of the PhoneBook
class. Same thing for the contacts. Each one of them must be instantiated as an instance
of the Contact class. You’re free to design the classes as you like but keep in mind that
anything that will always be used inside a class is private, and that anything that can be
used outside a class is public.

At program start-up, the phonebook is empty and the user is prompted to enter one
of three commands. The program only accepts ADD, SEARCH and EXIT.

• ADD: save a new contact
	◦ If the user enters this command, they are prompted to input the information
	of the new contact one field at a time. Once all the fields have been completed,
	add the contact to the phonebook.
	◦ The contact fields are: first name, last name, nickname, phone number, and
	darkest secret. A saved contact can’t have empty fields.

• SEARCH: display a specific contact
	◦ Display the saved contacts as a list of 4 columns: index, first name, last
	name and nickname.
	◦ Each column must be 10 characters wide. A pipe character (’|’) separates
	them. The text must be right-aligned. If the text is longer than the column,
	it must be truncated and the last displayable character must be replaced by a
	dot (’.’).
	◦ Then, prompt the user again for the index of the entry to display. If the index
	is out of range or wrong, define a relevant behavior. Otherwise, display the
	contact information, one field per line.

• EXIT
	◦ The program quits and the contacts are lost forever!

• Any other input is ignored.

Once a command has been correctly executed, the program waits for another one. It
stops when the user inputs EXIT.

Give a relevant name to your executable.




std::vector
één aaneengesloten blok, net als een array. Snel op index (v[5]), snel achteraan toevoegen

std::list
losse vakjes die naar elkaar wijzen (linked list)	snel ergens in het midden toevoegen of verwijderen

std::deque
blokken, aan twee kanten uitbreidbaar	snel vooraan én achteraan toevoegen
Double-Ended QUEue: een rij die aan beide uiteinden open is.
Het verschil met een vector: een vector is één groot blok geheugen. Vooraan iets toevoegen betekent dat alles één plek moet opschuiven, en dat is traag. Een deque bestaat intern uit meerdere kleinere blokken. Hij kan vooraan gewoon een nieuw blok ervoor zetten, dus vooraan toevoegen is snel.

std::stack
Een stack is een stapel, zoals een stapel borden:
De regel is LIFO: Last In, First Out. Wat je het laatst erop legt, haal je er het eerst weer af. Je mag alleen:

functie	wat het doet
push(x)	x bovenop leggen
pop()	het bovenste weghalen (geeft niets terug!)
top()	het bovenste bekijken
size()	hoeveel er op de stapel liggen
empty()	is de stapel leeg?