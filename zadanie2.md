### Marketing kolejowy

Operator kolejowy oferuje sieć połączeń pomiędzy stacjami. Koszt biletu między stacjami jest taki sam w obie strony. 
Klient, który podróżuje od stacj A do stacji X, z przesiadkami pomiędzy stacjami, kupuje najtańsze bilety łączące te stacje. 
Operator rozważa kilka nowych połączeń pomiędzy stacjami, przy czym jego służby marketingowe określiły taką strategię cenową, że cena nowego połączenia musi wynosić od 1 PLN wzwyż, przy czym całkowity najniższy koszt pomiędzy dwoma określonymi stacjaim Y i Z, po wprowadzeniu tego nowego połączenia, musi wynosić dokłazdnie Q PLN.
W ramach wprowadzania nowego połączenia nie można modyfikować istniejących kosztów połączeń. Z przyczyn praktycznych cena jest zaokrąglana do pełnych złotych.  

### Przykłady:

#### Przykład 1 

```
C -5- D
|     |
3     x
|     |
B -4- A
```

x oznacza, że nie ma połączenia pomiędzy stacjami, ale można go w tym miejscu wprowadzić, liczby oznaczają koszt istniejącego połączenia.

wymagany całkowity koszt pomiędzy stacjami A  C : 6

wynik
```
C -5- D
|     |
3     1
|     |
B -4- A
```

#### Przykład 2
``` 
C -x- A -x- D -x- E -x- B
```
wymagany całkowity koszt pomiędzy stacjami A  B : 5 

wynik:
```
 C -x- A -3- D -1- E -1- B 
```

#### Przykład 3
```
C -5- A -x- B
```

wymagany całkowity koszt pomiędzy stacjami A  C : 6

wynik : brak rozwiązania