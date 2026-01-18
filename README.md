# Maze Game (C++)

Ovo je jednostavna tekstualna igra labirinta napravljena u C++ kao studentski projekt.
Igra se odvija u konzoli, a cilj je pronaći izlaz iz labirinta prije nego što istekne vrijeme.

## Opis igre
Labirint se nasumično generira pri svakom pokretanju igre.
Igrač započinje na početnoj poziciji i mora se kretati kroz labirint koristeći osnovne smjerove.
U labirintu postoje zidovi koji blokiraju prolaz, kao i opasna polja koja oduzimaju život.

Nakon prvog poteza pokreće se timer od 2 minute.
Ako igrač ne pronađe izlaz na vrijeme ili izgubi sve živote, igra završava.

## Pravila
- Igrač počinje s 3 života
- Stajanjem na opasno polje gubi se 1 život
- Izlaz je uvijek dostupan i može se dosegnuti
- Igra završava pobjedom ili porazom

## Kontrole
- N – kretanje prema sjeveru
- S – kretanje prema jugu
- E – kretanje prema istoku
- W – kretanje prema zapadu
- Q – izlaz iz igre

## Hintovi
Tijekom igre igrač može dobiti tekstualne poruke koje daju dojam smjera izlaza
ili upozoravaju na opasnost u blizini.

## Pokretanje
Projekt se može pokrenuti pomoću Makefile-a ili kompajliranjem svih .cpp datoteka:

g++ *.cpp -o maze_game
./maze_game
