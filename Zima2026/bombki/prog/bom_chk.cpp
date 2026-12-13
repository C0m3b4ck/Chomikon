#include <bits/stdc++.h>
using namespace std;

// Checkerka do zadania "Pakowanie Bombek" (bom).
//
// Protokol (OKI - https://oki.org.pl/paczka-szkopul/):
//   argv[1] - sciezka pliku wejsciowego testu (.in)
//   argv[2] - odpowiedz uzytkownika
//   argv[3] - poprawna odpowiedz wzorcowa (.out)
//
// Wyjscie (dokladnie 3 linie):
//   linia 1: OK albo WRONG
//   linia 2: komentarz (pusta linia, gdy brak komentarza)
//   linia 3: procent punktow [0, 100]; brany pod uwage tylko przy OK
//
// Punktacja (zadanie, maks. 100 pkt):
//   obie linie poprawne            -> OK,    100%
//   poprawny tylko pierwszy wiersz -> OK,     30%   (regula: "poprawny tylko pierwszy wiersz" - 30 pkt)
//   bledny pierwszy wiersz         -> WRONG,  0%
//   Pozostale regulacje oceniania (N = 1 -> 10 pkt, N >= 100 -> 20 pkt,
//   brak dodatkowych ograniczen -> 40 pkt) to grupy testów konfigurowane
//   w config.yml; checkerka tylko przyznaje procent punktow za ten test.

// Zwraca nie-puste linie z pliku, bez bialych znaków ze brzegow.
static vector<string> readLines(const string& path)
{
	vector<string> out;
	ifstream f(path);
	string line;
	while (getline(f, line))
	{
		size_t b = line.find_first_not_of(" \t\r");
		if (b == string::npos)
			continue; // pusta linia - pomijana
		size_t e = line.find_last_not_of(" \t\r");
		out.push_back(line.substr(b, e - b + 1));
	}
	return out;
}

static string valueAt(const vector<string>& v, size_t i)
{
	return i < v.size() ? v[i] : string("(brak)");
}

int main(int argc, char** argv)
{
	if (argc < 4)
	{
		cout << "WRONG\n";
		cout << "Uzycie: " << (argc > 0 ? argv[0] : "bom_chk")
		     << " plik.in odpowiedz_uzytkownika plik.out\n";
		cout << "0\n";
		return 0;
	}

	vector<string> got = readLines(argv[2]);
	vector<string> exp = readLines(argv[3]);

	string g1 = valueAt(got, 0), g2 = valueAt(got, 1);
	string e1 = valueAt(exp, 0), e2 = valueAt(exp, 1);

	bool line1ok = (g1 == e1);
	bool line2ok = (g2 == e2);

	if (line1ok && line2ok)
	{
		// pelna poprawnosc
		cout << "OK\n\n100\n";
	}
	else if (line1ok)
	{
		// "poprawny tylko pierwszy wiersz" - 30% punktow
		cout << "OK\n";
		cout << "oczekiwano: " << e2 << ", otrzymano: " << g2
		     << " (poprawny tylko pierwszy wiersz)\n";
		cout << "30\n";
	}
	else
	{
		// pierwszy wiersz (TAK/NIE) niezgodny ze wzorcem - 0%
		string comment;
		if (!line1ok)
			comment += "oczekiwano: " + e1 + ", otrzymano: " + g1;
		if (!line2ok)
		{
			if (!comment.empty())
				comment += "; ";
			comment += "oczekiwano: " + e2 + ", otrzymano: " + g2;
		}
		cout << "WRONG\n" << comment << "\n0\n";
	}
	return 0;
}