// Generator testów do zadania "Pakowanie Bombek" (bom).
//
// Użycie:  bom_gen <katalog>   — tworzy pliki <katalog>/bomXX.in
//
// Deterministyczny: testy losowe z utwardzonych ziaren (hash SplitMix64),
// wyniki identyczne przy każdym uruchomieniu.
//
// Grupy testów (zgodnie z tabelą oceniania z treści zadania):
//   bom0a, bom0b   — przykłady z treści zadania
//   bom1a-d        — grupa N = 1                        (10 pkt)
//   bom2a-f        — grupa N >= 100                     (20 pkt)
//   bom3a-h        — grupa "brak dodatkowych ograniczeń" (40 pkt)
//
// Limity paczki:
//   * każdy plik .in <= 100 MB (twardy limit — generator przerywa pracę z błędem),
//   * wartości w granicach z treści: N <= 10 000 000, R, V, L <= 100 000 000,
//     0 <= O <= 10 000 000,
//   * "blisko maks." N oznacza 10^7 (maksimum z treści): rozwiązanie wzorcowe
//     trzyma 8 B na pudełko, więc N = 10^7 daje ~80 MB RAM i plik wejściowy
//     mieszczący się w limicie 100 MB.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <string>
#include <sys/stat.h>
#include <vector>

static const long long LIMIT_BYTES = 100000000LL; // 100 MB na plik .in
static const long long MAXV = 100000000LL;        // 100 000 000 — limit z treści

// Szybki deterministyczny hash (splitmix64) — czysta funkcja (seed, i).
static uint64_t mix64(uint64_t x)
{
	x += 0x9E3779B97F4A7C15ULL;
	x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
	x = (x ^ (x >> 27)) * 0x9E3779B97F4A7C15ULL;
	return x ^ (x >> 31);
}

static long long randRange(long long seed, long long i, long long lo, long long hi)
{
	uint64_t x = mix64((uint64_t)seed * 0x9E3779B97F4A7C15ULL + (uint64_t)i);
	return lo + (long long)(x % (uint64_t)(hi - lo + 1));
}

using Gen = std::function<long long(long long)>;

static void writeTest(const std::string& dir, const char* name, long long N, long long R,
					  const Gen& gv, long long O, const Gen& gl)
{
	std::string path = dir + "/" + name + ".in";
	FILE* f = fopen(path.c_str(), "w");
	if (!f)
	{
		perror(path.c_str());
		exit(1);
	}
	static char buf[1 << 20];
	setvbuf(f, buf, _IOFBF, sizeof(buf));
	fprintf(f, "%lld %lld\n", N, R);
	for (long long i = 0; i < N; i++)
		fprintf(f, "%lld\n", gv(i));
	fprintf(f, "%lld\n", O);
	for (long long j = 0; j < O; j++)
		fprintf(f, "%lld\n", gl(j));
	fclose(f);

	struct stat st;
	if (stat(path.c_str(), &st) != 0)
	{
		perror(path.c_str());
		exit(1);
	}
	if (st.st_size > LIMIT_BYTES)
	{
		fprintf(stderr, "BLAD: %s ma rozmiar %.1f MB > limit 100 MB\n", name, st.st_size / 1e6);
		exit(1);
	}
	printf("%-6s N=%-9lld R=%-9lld O=%-7lld %8.2f MB\n", name, N, R, O, st.st_size / 1e6);
}

// Pomocnicze: test z jawnymi listami V i L.
static void writeListTest(const std::string& dir, const char* name, long long N, long long R,
						  const std::vector<long long>& V, const std::vector<long long>& L)
{
	writeTest(dir, name, N, R,
			  [&](long long i) { return V[(size_t)i]; },
			  (long long)L.size(),
			  [&](long long j) { return L[(size_t)j]; });
}

int main(int argc, char** argv)
{
	if (argc < 2)
	{
		fprintf(stderr, "Uzycie: %s <katalog_na_pliki_in>\n", argv[0]);
		return 1;
	}
	std::string dir = argv[1];

	// === Przykłady z treści zadania ===
	writeListTest(dir, "bom0a", 1, 3, {50}, {20, 30});                 // TAK 0
	writeListTest(dir, "bom0b", 2, 4, {51, 72}, {20, 20, 81});         // NIE 2 (brakuje 2)

	// === Grupa 1: N = 1 (10 pkt) ===
	writeListTest(dir, "bom1a", 1, 1, {1}, {1});                       // TAK 0 — minimalne
	writeListTest(dir, "bom1b", 1, MAXV, {MAXV}, {MAXV - 1, MAXV, 7}); // TAK; V, R, L blisko maks.
	writeListTest(dir, "bom1c", 1, MAXV, {MAXV - 2}, {MAXV - 3, MAXV - 3}); // TAK; V, L o 2-3 od maks.
	writeListTest(dir, "bom1d", 1, 1, {MAXV}, {MAXV - 1});             // NIE 1 — brakuje dokładnie 1

	// === Grupa 2: N >= 100 (20 pkt) ===
	{
		// losowe, N dokładnie 100 (granica grupy)
		auto gv = [](long long i) { return randRange(101, i, 1, 100); };
		auto gl = [](long long j) { return randRange(102, j, 1, 100); };
		writeTest(dir, "bom2a", 100, 50, gv, 100, gl);
	}
	{
		// dokładna granica TAK: minimalna liczba ruchów k = 34 = R -> TAK 0
		auto gv = [](long long) { return 1LL; };
		auto gl = [](long long j) { return j < 33 ? 3LL : 1LL; };
		writeTest(dir, "bom2b", 100, 34, gv, 34, gl);
	}
	{
		// dokładna granica NIE: k = 34 > R = 33 -> NIE 34
		auto gv = [](long long) { return 1LL; };
		auto gl = [](long long j) { return j < 33 ? 3LL : 1LL; };
		writeTest(dir, "bom2c", 100, 33, gv, 34, gl);
	}
	{
		// losowe, duże wartości, R blisko maks.
		auto gv = [](long long i) { return randRange(201, i, 1, MAXV); };
		auto gl = [](long long j) { return randRange(202, j, 1, MAXV); };
		writeTest(dir, "bom2d", 1000, MAXV, gv, 2000, gl);
	}
	{
		// blisko maks. N (#1): N = 10^7, jedno pudełko 10^8, reszta 1
		long long N = 10000000;
		auto gv = [](long long i) { return i == 0 ? MAXV : 1LL; };
		writeTest(dir, "bom2e", N, MAXV, gv, 2, [](long long) { return MAXV; });
	}
	{
		// blisko maks. N (#2): N = 10^7, losowe V z wąskiego przedziału
		// (żeby plik zmieścił się w 100 MB); zestawy L po 10^8 tak dobrane,
		// że suma_L >= suma_V (ścieżka "ruchy", nie "brakuje bombek").
		long long N = 10000000;
		auto gv = [&](long long i) { return randRange(301, i, 1, 1000); };
		long long sum = 0;
		for (long long i = 0; i < N; i++)
			sum += gv(i);
		long long O = sum / MAXV + 1; // gwarantuje sum_L >= sum_V
		writeTest(dir, "bom2f", N, MAXV, gv, O, [](long long) { return MAXV; });
	}

	// === Grupa 3: brak dodatkowych ograniczeń (40 pkt) ===
	writeListTest(dir, "bom3a", 5, 3, {10, 20, 30, 40, 50}, {});       // O = 0 -> NIE 150
	writeListTest(dir, "bom3b", 2, 1, {1, 1}, {1, 1});                 // minimalne: NIE 2 (k = 2 > R)
	writeListTest(dir, "bom3c", 3, 5, {MAXV, MAXV - 1, MAXV}, {MAXV, MAXV, MAXV - 1, 1}); // równowaga z zapasem 1 -> TAK 1
	writeListTest(dir, "bom3d", 2, 3, {5, 7}, {1, 2, 3, 4, 5});        // k = 3 = R -> TAK 3
	{
		// losowe małe
		auto gv = [](long long i) { return randRange(401, i, 1, MAXV); };
		auto gl = [](long long j) { return randRange(402, j, 1, MAXV); };
		writeTest(dir, "bom3e", 50, 1000, gv, 50, gl);
	}
	writeListTest(dir, "bom3f", 2, 2, {MAXV, MAXV}, {MAXV, MAXV});     // k = 2 = R -> TAK 0
	{
		// średnio duże: N = 10^6, losowe V do 10^8; L po 10^8 (sum_L >= sum_V)
		long long N = 1000000;
		auto gv = [&](long long i) { return randRange(501, i, 1, MAXV); };
		long long sum = 0;
		for (long long i = 0; i < N; i++)
			sum += gv(i);
		long long O = sum / MAXV + 1;
		writeTest(dir, "bom3g", N, MAXV, gv, O, [](long long) { return MAXV; });
	}
	{
		// losowe małe #2
		auto gv = [](long long i) { return randRange(601, i, 1, MAXV); };
		auto gl = [](long long j) { return randRange(602, j, 1, MAXV); };
		writeTest(dir, "bom3h", 13, 100, gv, 20, gl);
	}

	printf("Wygenerowano 20 testów w %s/\n", dir.c_str());
	return 0;
}