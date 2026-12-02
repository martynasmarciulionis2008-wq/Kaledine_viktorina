#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <limits>
#include <utility>
#include <algorithm>
#include <windows.h>
#include <ctime>
using namespace std;

const int MAX_KOMANDOS = 100;
const int TURAI = 3;
const int ETAPAI = 4;

struct Komanda
{
    string pavadinimas;
    int etapoTaskai[TURAI][ETAPAI];
    bool patvirtinta[TURAI][ETAPAI];
};

// Funkciju prototipai
void issaugoti(Komanda mas[], int n);
bool nuskaityti(Komanda mas[], int &n);
void ivestiRezultatus(Komanda mas[], int n);
void rodytiRezultatus(Komanda mas[], int n);
void pataisytiRezultatus(Komanda mas[], int n);
void generuotiProjektoriu(Komanda mas[], int n);
void patvirtintiEtapa(Komanda mas[], int n);
void archyvuotiRezultatus(Komanda mas[], int n);
void isvalytiRezultatus(Komanda mas[], int &n);

int main()
{
   SetConsoleOutputCP(CP_UTF8);
SetConsoleCP(CP_UTF8);

    Komanda komandos[MAX_KOMANDOS];

    int komanduSkaicius = 0;

    cout << "====================================" << endl;
    cout << "       Protmūšis" << endl;
    cout << "====================================" << endl;

    // Bandome nuskaityti ankstesnius rezultatus

    if (nuskaityti(komandos, komanduSkaicius))
    {
        cout << endl;
        cout << "Rasti issaugoti duomenys!" << endl;
        cout << "Uzregistruota komandu: "
             << komanduSkaicius << endl;
    }
    else
    {
        cout << endl;
        cout << "Iveskite komandu skaiciu: ";
        cin >> komanduSkaicius;

        if (komanduSkaicius < 1 ||
            komanduSkaicius > MAX_KOMANDOS)
        {
            cout << "Neteisingas komandu skaicius!" << endl;
            return 0;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (int i = 0; i < komanduSkaicius; i++)
        {
            cout << i + 1 << " komandos pavadinimas: ";
            getline(cin, komandos[i].pavadinimas);

            for (int t = 0; t < TURAI; t++)
            {
                for (int e = 0; e < ETAPAI; e++)
                {
                    komandos[i].etapoTaskai[t][e] = -1;
                    komandos[i].patvirtinta[t][e] = false;
                }
            }
        }

        issaugoti(komandos, komanduSkaicius);
    }

    generuotiProjektoriu(komandos, komanduSkaicius);

    int pasirinkimas;

    do
    {
        cout << endl;
        cout << "============== MENIU ==============" << endl;
        cout << "1. Ivesti etapo rezultatus" << endl;
        cout << "2. Perziureti turnyrine lentele" << endl;
        cout << "3. Pataisyti rezultatus" << endl;
        cout << "4. Patvirtinti etapo rezultatus" << endl;
        cout << "5. Isvalyti visus rezultatus (issaugant archyve)" << endl;
        cout << "0. Baigti darba" << endl;
        cout << "===================================" << endl;

        cout << "Pasirinkite veiksma: ";
        cin >> pasirinkimas;

        switch (pasirinkimas)
        {
            case 1:
                ivestiRezultatus(komandos, komanduSkaicius);
                break;

            case 2:
                rodytiRezultatus(komandos, komanduSkaicius);
                break;

            case 3:
                pataisytiRezultatus(komandos, komanduSkaicius);
                break;

            case 4:
                patvirtintiEtapa(komandos, komanduSkaicius);
                break;

            case 5:
                isvalytiRezultatus(komandos, komanduSkaicius);
                break;

            case 0:
                issaugoti(komandos, komanduSkaicius);
                cout << "Duomenys issaugoti. Programa baigia darba." << endl;
                break;

            default:
                cout << "Neteisingas pasirinkimas!" << endl;
        }

    } while (pasirinkimas != 0);

    return 0;
}

// ========================================
// DUOMENU ISSAUGOJIMAS
// ========================================

void issaugoti(Komanda mas[], int n)
{
    ofstream failas("rezultatai.txt");

    if (!failas)
    {
        cout << "Nepavyko issaugoti duomenu!" << endl;
        return;
    }

    failas << n << endl;

    for (int i = 0; i < n; i++)
    {
        failas << mas[i].pavadinimas << endl;

        for (int t = 0; t < TURAI; t++)
        {
            for (int e = 0; e < ETAPAI; e++)
            {
                failas << mas[i].etapoTaskai[t][e] << " ";
            }
        }

        failas << endl;
    }

    failas.close();

// Issaugome patvirtinimus
ofstream patvirtinimuFailas("patvirtinimai.txt");

for (int i = 0; i < n; i++)
{
    for (int t = 0; t < TURAI; t++)
    {
        for (int e = 0; e < ETAPAI; e++)
        {
            patvirtinimuFailas << mas[i].patvirtinta[t][e] << " ";
        }
    }

    patvirtinimuFailas << endl;
}

patvirtinimuFailas.close();

cout << "Duomenys issaugoti!" << endl;
}

// ========================================
// DUOMENU NUSKAITYMAS
// ========================================

bool nuskaityti(Komanda mas[], int &n)
{
    ifstream failas("rezultatai.txt");

    if (!failas)
    {
        return false;
    }

    if (!(failas >> n) || n < 1 || n > MAX_KOMANDOS)
    {
        return false;
    }

    failas.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < n; i++)
    {
        if (!getline(failas, mas[i].pavadinimas))
        {
            return false;
        }

        for (int t = 0; t < TURAI; t++)
        {
            for (int e = 0; e < ETAPAI; e++)
            {
                if (!(failas >> mas[i].etapoTaskai[t][e]))
                {
                    return false;
                }
            }
        }

        failas.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    failas.close();

// Nuskaitome patvirtinimus
ifstream patvirtinimuFailas("patvirtinimai.txt");

if (patvirtinimuFailas)
{
    for (int i = 0; i < n; i++)
    {
        for (int t = 0; t < TURAI; t++)
        {
            for (int e = 0; e < ETAPAI; e++)
            {
                if (!(patvirtinimuFailas >> mas[i].patvirtinta[t][e]))
                {
                    mas[i].patvirtinta[t][e] = false;
                }
            }
        }
    }

    patvirtinimuFailas.close();
}
else
{
    // Jei patvirtinimu failo dar nera
    for (int i = 0; i < n; i++)
    {
        for (int t = 0; t < TURAI; t++)
        {
            for (int e = 0; e < ETAPAI; e++)
            {
                mas[i].patvirtinta[t][e] = false;
            }
        }
    }
}

return true;
}

// ========================================
// REZULTATU SUVEDIMAS
// ========================================

void ivestiRezultatus(Komanda mas[], int n)
{
    if (n <= 0)
    {
        cout << "Nera uzregistruotu komandu. Pirmiausia uzregistruokite komandas." << endl;
        return;
    }

    int turas = -1;
    int etapas = -1;

    // Randame pirma etapa, kurio rezultatai dar neivesti visoms komandoms.
    // Etapai tikrinami is eiles: 1 turas, 1-4 etapai, tada 2 ir 3 turai.
    for (int t = 0; t < TURAI; t++)
    {
        for (int e = 0; e < ETAPAI; e++)
        {
            bool visiIvesti = true;

            for (int i = 0; i < n; i++)
            {
                if (mas[i].etapoTaskai[t][e] == -1)
                {
                    visiIvesti = false;
                    break;
                }
            }

            if (!visiIvesti)
            {
                turas = t;
                etapas = e;
                break;
            }
        }

        if (turas != -1)
            break;
    }

    if (turas == -1)
    {
        cout << "Visu 3 turu visi 4 etapai jau ivesti!" << endl;
        cout << "Jei reikia pakeisti rezultata, pasirinkite meniu 3." << endl;
        return;
    }

    cout << endl;
    cout << "Automatiskai pasirinktas kitas neivestas etapas:" << endl;
    cout << turas + 1 << " turas, " << etapas + 1 << " etapas" << endl;
    cout << "Iveskite kiekvienos komandos taskus (0-10):" << endl;
    cout << endl;

    for (int i = 0; i < n; i++)
    {
        int taskai;

        do
        {
            cout << mas[i].pavadinimas << ": ";
            cin >> taskai;

            if (taskai < 0 || taskai > 10)
            {
                cout << "Iveskite skaiciu nuo 0 iki 10!" << endl;
            }

        } while (taskai < 0 || taskai > 10);

        mas[i].etapoTaskai[turas][etapas] = taskai;
        mas[i].patvirtinta[turas][etapas] = false;
    }

    cout << "Rezultatai uzregistruoti " << turas + 1
         << " turo " << etapas + 1 << " etapui!" << endl;
    cout << "Etapa reikia patvirtinti pasirinkus meniu 4." << endl;

    issaugoti(mas, n);
}

// ========================================
// TURNYRINE LENTELE
// ========================================

void rodytiRezultatus(Komanda mas[], int n)
{
    int bendriTaskai[MAX_KOMANDOS] = {};
    int turoTaskai[MAX_KOMANDOS][TURAI] = {};
    int indeksai[MAX_KOMANDOS];

    for (int i = 0; i < n; i++)
    {
        indeksai[i] = i;

        for (int t = 0; t < TURAI; t++)
        {
            for (int e = 0; e < ETAPAI; e++)
            {
                int taskai = mas[i].etapoTaskai[t][e];

                if (taskai >= 0)
                {
                    turoTaskai[i][t] += taskai;
                }
            }

            bendriTaskai[i] += turoTaskai[i][t];
        }
    }

    // Rikiavimas

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (bendriTaskai[indeksai[j]] <
                bendriTaskai[indeksai[j + 1]])
            {
                swap(indeksai[j], indeksai[j + 1]);
            }
        }
    }

    cout << endl;
    cout << "================ TURNYRINE LENTELE ================" << endl;

    cout << left << setw(5) << "Vieta"
         << setw(20) << "Komanda"
         << setw(12) << "1 turas"
         << setw(12) << "2 turas"
         << setw(12) << "3 turas"
         << setw(12) << "Viso" << endl;

    cout << "---------------------------------------------------" << endl;

    for (int i = 0; i < n; i++)
    {
        int k = indeksai[i];

        cout << left << setw(5) << i + 1
             << setw(20) << mas[k].pavadinimas
             << setw(12) << turoTaskai[k][0]
             << setw(12) << turoTaskai[k][1]
             << setw(12) << turoTaskai[k][2]
             << setw(12) << bendriTaskai[k] << endl;
    }

    cout << "===================================================" << endl;
}

// ========================================
// REZULTATU TAISYMAS
// ========================================

void pataisytiRezultatus(Komanda mas[], int n)
{
    int turas, etapas;

    cout << "Pasirinkite tura (1-3): ";
    cin >> turas;

    cout << "Pasirinkite etapa (1-4): ";
    cin >> etapas;

    if (turas < 1 || turas > 3 ||
        etapas < 1 || etapas > 4)
    {
        cout << "Neteisingas pasirinkimas!" << endl;
        return;
    }

    cout << endl;

    for (int i = 0; i < n; i++)
    {
        cout << i + 1 << ". " << mas[i].pavadinimas
             << " (dabartinis rezultatas: ";

        int dabartiniai = mas[i].etapoTaskai[turas - 1][etapas - 1];

        if (dabartiniai == -1)
            cout << "neivesta";
        else
            cout << dabartiniai;

        cout << ")" << endl;
    }

    int nr;

    cout << "Pasirinkite komandos numeri: ";
    cin >> nr;

    if (nr < 1 || nr > n)
    {
        cout << "Neteisingas numeris!" << endl;
        return;
    }

    int taskai;

    cout << "Iveskite nauja rezultata (0-10): ";
    cin >> taskai;

    if (taskai < 0 || taskai > 10)
    {
        cout << "Neteisingas rezultatas!" << endl;
        return;
    }

    mas[nr - 1].etapoTaskai[turas - 1][etapas - 1] = taskai;
    mas[nr - 1].patvirtinta[turas - 1][etapas - 1] = false;

    cout << "Rezultatas pataisytas! Etapa reikia patvirtinti is naujo." << endl;

    issaugoti(mas, n);
}
void generuotiProjektoriu(Komanda mas[], int n)
{
    ofstream failas("index.html");

    if (!failas)
    {
        cout << "Nepavyko sukurti projektoriaus failo!" << endl;
        return;
    }

    int taskai[MAX_KOMANDOS][4] = {};

    for (int i = 0; i < n; i++)
    {
        for (int t = 0; t < TURAI; t++)
        {
            for (int e = 0; e < ETAPAI; e++)
            {
                if (mas[i].patvirtinta[t][e] && mas[i].etapoTaskai[t][e] >= 0)
                {
                    taskai[i][t] += mas[i].etapoTaskai[t][e];
                }
            }
        }

        taskai[i][3] = taskai[i][0] + taskai[i][1] + taskai[i][2];
    }

    int eile[MAX_KOMANDOS];

    for (int i = 0; i < n; i++)
        eile[i] = i;

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (taskai[eile[j]][3] < taskai[eile[j + 1]][3])
            {
                swap(eile[j], eile[j + 1]);
            }
        }
    }

    failas << R"HTML(
<!DOCTYPE html>
<html lang="lt">
<head>
<meta charset="UTF-8">
<meta http-equiv="refresh" content="3">
<title>Protmūšio rezultatai</title>
<style>
body {
    background: radial-gradient(circle at top, #173b32 0%, #101827 58%, #0b1420 100%);
    color: #fff8e7;
    font-family: Arial, sans-serif;
    text-align: center;
    margin: 0;
    padding: 20px 10px 50px;
    overflow-x: hidden;
}
body::before {
    content: "❄       ✦        ❄          ✧        ❄       ✦        ❄";
    display: block;
    color: #d9f2ff;
    font-size: 25px;
    letter-spacing: 12px;
    margin: 0 auto 12px;
    text-shadow: 0 0 12px #9bdcff;
}
h1 {
    font-size: 45px;
    color: #f4d47c;
    text-shadow: 0 0 12px rgba(244, 212, 124, 0.35);
    margin: 18px 0 28px;
}
table {
    margin: auto;
    border-collapse: collapse;
    width: 85%;
    font-size: 28px;
    box-shadow: 0 10px 30px rgba(0,0,0,0.25);
    background: rgba(13, 29, 43, 0.88);
}
th, td {
    padding: 18px;
    border-bottom: 2px solid #36564e;
}
th {
    background: linear-gradient(90deg, #174d3b, #245b45);
    color: #fff4d6;
    border-bottom: 2px solid #d2ad55;
}
.ranking tr:nth-child(2) { color: #ffd966; }
.ranking tr:nth-child(3) { color: silver; }
.ranking tr:nth-child(4) { color: #cd7f32; }
.details {
    margin-top: 55px;
    margin-bottom: 50px;
    width: 95%;
    font-size: 21px;
}
.details th, .details td {
    padding: 13px 10px;
    border: 1px solid #36564e;
}
.details th { background: #245b45; }
.details td {
    background: rgba(20, 48, 45, 0.92);
    color: #f4f0df;
}
.details tr:nth-child(even) td { background: rgba(31, 62, 54, 0.92); }
.details .team-name {
    font-weight: bold;
    text-align: left;
}
.details-title {
    margin-top: 55px;
    font-size: 36px;
}
</style>
</head>
<body>
<h1>🎄 PROTMŪŠIO REZULTATAI 🎄</h1>
<table class="ranking">
<tr>
<th>Vieta</th>
<th>Komanda</th>
<th>1 turas</th>
<th>2 turas</th>
<th>3 turas</th>
<th>Iš viso</th>
</tr>
)HTML";

    for (int i = 0; i < n; i++)
    {
        int k = eile[i];

        failas << "<tr>";
        failas << "<td>" << i + 1 << "</td>";
        failas << "<td>" << mas[k].pavadinimas << "</td>";
        failas << "<td>" << taskai[k][0] << "</td>";
        failas << "<td>" << taskai[k][1] << "</td>";
        failas << "<td>" << taskai[k][2] << "</td>";
        failas << "<td><b>" << taskai[k][3] << "</b></td>";
        failas << "</tr>";
    }

    // Antroji lentele: atskiru turu visu keturiu etapu rezultatai.
    failas << R"HTML(
</table>

<h1 class="details-title">❄ DETALŪS ETAPŲ REZULTATAI ❄</h1>

<table class="details">
<tr>
    <th rowspan="2">Komanda</th>
    <th colspan="4">1 turas</th>
    <th colspan="4">2 turas</th>
    <th colspan="4">3 turas</th>
</tr>
<tr>
    <th>1 etapas</th>
    <th>2 etapas</th>
    <th>3 etapas</th>
    <th>4 etapas</th>
    <th>1 etapas</th>
    <th>2 etapas</th>
    <th>3 etapas</th>
    <th>4 etapas</th>
    <th>1 etapas</th>
    <th>2 etapas</th>
    <th>3 etapas</th>
    <th>4 etapas</th>
</tr>
)HTML";

    // Komandas rodome ta pačia eile kaip ir pagrindinėje turnyrinėje lentelėje.
    for (int i = 0; i < n; i++)
    {
        int k = eile[i];

        failas << "<tr>";
        failas << "<td class='team-name'>" << mas[k].pavadinimas << "</td>";

        for (int t = 0; t < TURAI; t++)
        {
            for (int e = 0; e < ETAPAI; e++)
            {
                failas << "<td>";

                if (mas[k].patvirtinta[t][e] &&
                    mas[k].etapoTaskai[t][e] >= 0)
                {
                    failas << mas[k].etapoTaskai[t][e];
                }
                else
                {
                    failas << "&ndash;";
                }

                failas << "</td>";
            }
        }

        failas << "</tr>";
    }

    failas << R"HTML(
</table>
<p style="color:#c8dfd2; margin-top:35px; font-size:20px;">✨ Gražių švenčių ir sėkmės komandoms! ✨</p>
</body>
</html>
)HTML";

    failas.close();
}


// ========================================
// ETAPO REZULTATU PATVIRTINIMAS
// ========================================

void patvirtintiEtapa(Komanda mas[], int n)
{
    int turas, etapas;

    cout << "Pasirinkite tura (1-3): ";
    cin >> turas;

    cout << "Pasirinkite etapa (1-4): ";
    cin >> etapas;

    if (turas < 1 || turas > TURAI ||
        etapas < 1 || etapas > ETAPAI)
    {
        cout << "Neteisingas pasirinkimas!" << endl;
        return;
    }

    // Patikriname, ar visu komandu rezultatai ivesti.
    for (int i = 0; i < n; i++)
    {
        if (mas[i].etapoTaskai[turas - 1][etapas - 1] == -1)
        {
            cout << "Negalima patvirtinti etapo!" << endl;
            cout << "Neivestas komandos rezultatas: "
                 << mas[i].pavadinimas << endl;
            return;
        }
    }

    // Patvirtiname pasirinkto etapo rezultatus visoms komandoms.
    for (int i = 0; i < n; i++)
    {
        mas[i].patvirtinta[turas - 1][etapas - 1] = true;
    }

    issaugoti(mas, n);
    generuotiProjektoriu(mas, n);

    cout << "Etapo rezultatai patvirtinti!" << endl;
    cout << "Jie dabar rodomi projektoriaus lenteleje." << endl;
}


// ========================================
// REZULTATU ARCHYVAVIMAS
// ========================================

void archyvuotiRezultatus(Komanda mas[], int n)
{
    // Nauji archyvai pridedami i failo gala, seni neperrasomi.
    ofstream failas("archyvas.txt", ios::app);

    if (!failas)
    {
        cout << "Nepavyko sukurti archyvo failo!" << endl;
        return;
    }

    time_t dabar = time(nullptr);
    tm *laikas = localtime(&dabar);

    failas << "\n========================================\n";
    if (laikas != nullptr)
    {
        failas << "Archyvo data: "
               << put_time(laikas, "%Y-%m-%d %H:%M:%S") << endl;
    }
    failas << "Komandu skaicius: " << n << endl;

    for (int i = 0; i < n; i++)
    {
        failas << "\nKomanda: " << mas[i].pavadinimas << endl;

        for (int t = 0; t < TURAI; t++)
        {
            failas << t + 1 << " turas: ";
            for (int e = 0; e < ETAPAI; e++)
            {
                failas << e + 1 << " etapas = ";
                if (mas[i].etapoTaskai[t][e] >= 0)
                    failas << mas[i].etapoTaskai[t][e];
                else
                    failas << "neivesta";

                failas << " ("
                       << (mas[i].patvirtinta[t][e] ? "patvirtinta" : "nepatvirtinta")
                       << "); ";
            }
            failas << endl;
        }
    }

    failas << "========================================\n";
    failas.close();
    cout << "Dabartiniai rezultatai issaugoti faile archyvas.txt." << endl;
}


// ========================================
// VISU REZULTATU ISVALYMAS
// ========================================

void isvalytiRezultatus(Komanda mas[], int &n)
{
    char atsakymas;

    cout << "\nDEMESIO! Bus isvalyti visu komandu rezultatai ir pavadinimai." << endl;
    cout << "Seni duomenys bus issaugoti archyve." << endl;
    cout << "Ar tikrai norite testi? (t/n): ";
    cin >> atsakymas;

    if (atsakymas != 't' && atsakymas != 'T')
    {
        cout << "Veiksmas atsauktas." << endl;
        return;
    }

    // Patikriname, ar archyva galima atidaryti pries valydami duomenis.
    ofstream patikra("archyvas.txt", ios::app);
    if (!patikra)
    {
        cout << "Nepavyko pasiekti archyvo. Duomenys nebuvo istrinti." << endl;
        return;
    }
    patikra.close();

    archyvuotiRezultatus(mas, n);

    // Isvalome aktyvu turnyra.
    n = 0;
    issaugoti(mas, n);
    generuotiProjektoriu(mas, n);

    cout << "\nSenas turnyras archyvuotas, komandu sarasas ir rezultatai istrinti." << endl;
    cout << "Ar norite uzregistruoti naujas komandas dabar? (t/n): ";
    cin >> atsakymas;

    if (atsakymas != 't' && atsakymas != 'T')
    {
        cout << "Komandu dabar registruoti nereikia." << endl;
        cout << "Kai kita karta paleisite programa, ji paprasys ivesti komandu skaiciu ir pavadinimus." << endl;
        return;
    }

    cout << "Iveskite naujo turnyro komandu skaiciu (1-"
         << MAX_KOMANDOS << "): ";
    cin >> n;

    if (n < 1 || n > MAX_KOMANDOS)
    {
        cout << "Neteisingas komandu skaicius. Komandos neuzregistruotos." << endl;
        n = 0;
        issaugoti(mas, n);
        generuotiProjektoriu(mas, n);
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < n; i++)
    {
        cout << i + 1 << " komandos pavadinimas: ";
        getline(cin, mas[i].pavadinimas);

        for (int t = 0; t < TURAI; t++)
        {
            for (int e = 0; e < ETAPAI; e++)
            {
                mas[i].etapoTaskai[t][e] = -1;
                mas[i].patvirtinta[t][e] = false;
            }
        }
    }

    issaugoti(mas, n);
    generuotiProjektoriu(mas, n);

    cout << "Naujos komandos uzregistruotos. Senu duomenu kopija yra archyvas.txt." << endl;
}
