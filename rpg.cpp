#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <utility>
#include <memory>
#include <random>
using namespace std;

class Personaj
{
private:
    string Nume;
    int Viata;
    int PutereBaza;
    int Id;
    int ViataMaxima;

public:
    Personaj()
        : Nume{}, Viata{}, PutereBaza{}, Id{}, ViataMaxima{}
    {
    }
    Personaj(string nume, int viata, int putereBaza, int id)
        : Nume{nume}, Viata{viata}, PutereBaza{putereBaza},
          Id{id}, ViataMaxima{viata}
    {
    }
    Personaj(const Personaj &p)
        : Nume{p.Nume}, Viata{p.Viata}, PutereBaza{p.PutereBaza}, Id{p.Id}, ViataMaxima{p.ViataMaxima}
    {
    }
    Personaj &operator=(const Personaj &p)
    {
        if (this != &p)
        {
            Nume = p.Nume;
            Viata = p.Viata;
            ViataMaxima = p.ViataMaxima;
            PutereBaza = p.PutereBaza;
            Id = p.Id;
        }
        return *this;
    }
    friend ostream &operator<<(ostream &out, const Personaj &p)
    {
        p.afisare(out);

        return out;
    }
    virtual ~Personaj() = default;
    virtual int ataca() = 0;
    int getViata() const
    {
        return Viata;
    }
    virtual int primesteLovitura(int dmg)
    {
        Viata = max(0, Viata - max(0, dmg));
        return Viata;
    }
    bool esteViu() const
    {
        if (Viata > 0)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    int getputere() const
    {
        return PutereBaza;
    }
    virtual void afisare(ostream &out) const
    {
        out << "Nume: " << Nume << '\n';
        out << "Viata: " << Viata << '\n';
        out << "PutereBAZA: " << PutereBaza << '\n';
        out << "ID: " << Id << '\n';
    }
    virtual Personaj *clone() const = 0;
    int getId() const
    {
        return Id;
    }
    const string &getNume() const
    {
        return Nume;
    }
    void afiseazaBaraViata() const
    {
        int procent = 0;

        if (ViataMaxima > 0)
        {
            procent = Viata * 100 / ViataMaxima;
        }

        int barePline = procent / 10;

        cout << Nume << " [";

        for (int i = 0; i < barePline; i++)
        {
            cout << "#";
        }

        for (int i = barePline; i < 10; i++)
        {
            cout << "-";
        }

        cout << "] " << procent << "%";
        cout << " (" << Viata << "/" << ViataMaxima << " HP)\n";
    }
    virtual int aplicacrit(int dmg);
};
int Personaj::ataca()
{
    return PutereBaza;
}
int Personaj::aplicacrit(int dmg)
{
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<int> distributie(1, 100);

    int sansa = distributie(gen);

    if (sansa <= 20)
    {
        cout << "CRITICAL HIT!\n";
        return dmg * 2;
    }

    return dmg;
}
class Razboinic : public Personaj
{
private:
    int Armura;
    int BonusAtac;

public:
    Razboinic()
        : Personaj(), Armura(), BonusAtac()
    {
    }
    Razboinic(string nume, int viata, int putereBaza, int id, int armura, int bonusatac)
        : Personaj(nume, viata, putereBaza, id), Armura(armura), BonusAtac(bonusatac)
    {
    }
    int ataca() override
    {
        return Personaj::ataca() + BonusAtac;
    }
    int primesteLovitura(int dmg) override
    {
        int damageFinal = max(0, dmg - Armura);
        return Personaj::primesteLovitura(damageFinal);
    }
    ~Razboinic()
    {
    }
    Personaj *clone() const override
    {
        return new Razboinic(*this); //* copiere polymorfica;
    }
    void afisare(ostream &out) const override
    {
        Personaj::afisare(out);
        out << "Armura:" << Armura << '\n';
        out << "Bonus Atac:" << BonusAtac << '\n';
    }
};
class Mag : public Personaj
{
private:
    int Mana;
    int Puterevraja;

public:
    Mag()
        : Personaj{}, Mana{}, Puterevraja{}
    {
    }
    Mag(string nume, int viata, int putereBaza, int id, int mana, int puterevraja)
        : Personaj(nume, viata, putereBaza, id), Mana(mana), Puterevraja(puterevraja)
    {
    }
    int ataca() override
    {
        if (Mana >= 10)
        {
            Mana = Mana - 10;
            return Personaj::ataca() + Puterevraja;
        }
        else
        {
            return Personaj::ataca();
        }
    }
    ~Mag()
    {
    }
    Personaj *clone() const override
    {
        return new Mag(*this);
    }
    void afisare(ostream &out) const override
    {
        Personaj::afisare(out);
        out << "Mana: " << Mana << '\n';
        out << "Bonus magic power: " << Puterevraja << '\n';
    }
};
class Arcas : public Personaj
{
private:
    int Sageti;
    int Bonussageti;

public:
    Arcas()
        : Personaj{}, Sageti{}, Bonussageti{}
    {
    }
    Arcas(string nume, int viata, int putereBaza, int id, int sageti, int bonussageti)
        : Personaj(nume, viata, putereBaza, id), Sageti{sageti}, Bonussageti{bonussageti}
    {
    }
    int ataca() override
    {
        if (Sageti >= 1)
        {
            Sageti--;
            return Personaj::ataca() + Bonussageti;
        }
        else
        {
            return Personaj::ataca();
        }
    }
    ~Arcas()
    {
    }
    Personaj *clone() const override
    {
        return new Arcas(*this);
    }
    void afisare(ostream &out) const override
    {
        Personaj::afisare(out);
        out << "Sageti :" << Sageti << '\n';
        out << "(bonus dmg) :" << Bonussageti << '\n';
    }
};
class Statistici
{
private:
    int Victorii;
    int Infrangeri;

public:
    Statistici(int victorii, int infrangeri)
        : Victorii{victorii}, Infrangeri(infrangeri)
    {
    }
    Statistici()
        : Victorii{}, Infrangeri{}
    {
    }
    Statistici(const Statistici &s)
        : Victorii{s.Victorii}, Infrangeri{s.Infrangeri}
    {
    }
    Statistici &operator=(const Statistici &s)
    {
        if (this != &s)
        {
            Victorii = s.Victorii;
            Infrangeri = s.Infrangeri;
        }
        return *this;
    }
    friend ostream &operator<<(ostream &out, const Statistici &s)
    {
        out << '\n';
        out << "VICTORII: " << s.Victorii << '\n';
        out << "INFRANGERI: " << s.Infrangeri << '\n';

        return out;
    }
    void adaugaVictorie()
    {
        Victorii++;
    }
    void adaugaInfrangeri()
    {
        Infrangeri++;
    }
};
class Player
{
private:
    string Nume;
    int Id;
    Statistici statistici;

public:
    Player()
        : Nume{}, Id{}, statistici{}
    {
    }
    Player(string nume, int id, const Statistici &s)
        : Nume{nume}, Id{id}, statistici{s}
    {
    }
    Player &operator=(const Player &p)
    {
        if (this != &p)
        {
            Nume = p.Nume;
            Id = p.Id;
            statistici = p.statistici;
        }
        return *this;
    }
    friend ostream &operator<<(ostream &out, const Player &p)
    {
        out << "NUME:" << p.Nume << '\n';
        out << "ID:" << p.Id << '\n';
        out << "Statistici:" << p.statistici << '\n';

        return out;
    }
    // MODIFICARE: Meniul turei afiseaza numele jucatorului.
    const string &getNume() const
    {
        return Nume;
    }
    void adaugavictorie()
    {
        statistici.adaugaVictorie();
    }
    void adaugainfrangere()
    {
        statistici.adaugaInfrangeri();
    }
};
class Duel
{
private:
    Personaj *p1;
    Personaj *p2;
    Player &j1;
    Player &j2;
    int NrRunda;
    bool Activ;

    // MODIFICARE: Fiecare jucator incepe duelul cu propria stamina.
    static constexpr int StaminaMaxima = 100;
    static constexpr int CostAtac = 25;
    static constexpr int Recuperare = 40;
    int stamina1 = StaminaMaxima;
    int stamina2 = StaminaMaxima;

    // MODIFICARE: Jucatorul alege o actiune valida inainte sa-si incheie tura.
    bool joacaTura(const Player &jucator, Personaj &personaj,
                   Personaj &adversar, int &stamina)
    {
        personaj.afiseazaBaraViata();

        while (true)
        {
            cout << jucator.getNume() << " | Stamina: "
                 << stamina << '/' << StaminaMaxima << '\n';
            cout << "1) Ataca (" << CostAtac << " stamina)\n"
                 << "2) Asteapta (+" << Recuperare << " stamina)\n"
                 << "Alegere: ";

            string alegere;
            if (!getline(cin, alegere))
            {
                return false;
            }

            if (alegere == "2")
            {
                stamina = min(StaminaMaxima, stamina + Recuperare);
                cout << jucator.getNume() << " asteapta | Stamina: "
                     << stamina << '/' << StaminaMaxima << '\n';
                return true;
            }

            if (alegere != "1")
            {
                cout << "Alege 1 sau 2.\n";
                continue;
            }

            if (stamina < CostAtac)
            {
                cout << "Stamina insuficienta. Alege sa astepti.\n";
                continue;
            }

            stamina -= CostAtac;
            int viataInitiala = adversar.getViata();
            int damage = personaj.ataca();
            adversar.primesteLovitura(personaj.aplicacrit(damage));

            cout << personaj.getNume() << " ataca " << adversar.getNume()
                 << " | -" << viataInitiala - adversar.getViata() << " HP\n";
            return true;
        }
    }

public:
    Duel(Personaj &p1, Personaj &p2, Player &j1, Player &j2)
        : p1{&p1}, p2{&p2}, j1{j1}, j2{j2}, NrRunda{1}, Activ{true}
    {
    }
    // MODIFICARE: Jucatorii aleg pe rand, iar un atac fatal incheie runda.
    bool simuleazaRunda()
    {
        if (!Activ)
        {
            return true;
        }

        if (!joacaTura(j1, *p1, *p2, stamina1))
        {
            return false;
        }

        if (!p2->esteViu())
        {
            j1.adaugavictorie();
            j2.adaugainfrangere();
            Activ = false;
            return true;
        }

        if (!joacaTura(j2, *p2, *p1, stamina2))
        {
            return false;
        }

        if (!p1->esteViu())
        {
            j2.adaugavictorie();
            j1.adaugainfrangere();
            Activ = false;
            return true;
        }

        ++NrRunda;
        return true;
    }
    int getnrrunda()
    {
        return NrRunda;
    }
    bool esteActiv() const
    {
        return Activ;
    }
};
class Arena
{
private:
    vector<unique_ptr<Personaj>> personaje;

public:
    void adaugaPersonaj(unique_ptr<Personaj> p)
    {
        personaje.push_back(move(p));
    }

    void afiseazaPersonaje() const
    {
        for (const auto &p : personaje)
        {
            cout << *p << '\n';
        }
    }
    Personaj &getPersonaj(int index)
    {
        return *personaje[index];
    }
};
int main()
{
    Arena arena;
    // RAZBOINICI
    arena.adaugaPersonaj(make_unique<Razboinic>("NINJA", 100, 18, 1, 10, 5));
    arena.adaugaPersonaj(make_unique<Razboinic>("Samurai", 120, 20, 2, 15, 8));
    arena.adaugaPersonaj(make_unique<Razboinic>("Barbar", 150, 25, 3, 5, 12));
    arena.adaugaPersonaj(make_unique<Razboinic>("Cavaler", 130, 15, 4, 20, 5));

    // MAGI
    arena.adaugaPersonaj(make_unique<Mag>("Vrajitor", 80, 10, 50, 20, 40));
    arena.adaugaPersonaj(make_unique<Mag>("Merlin", 90, 12, 51, 40, 25));
    arena.adaugaPersonaj(make_unique<Mag>("Necromant", 70, 15, 52, 50, 35));
    arena.adaugaPersonaj(make_unique<Mag>("Pyromancer", 75, 18, 53, 30, 45));

    // ARCASI
    arena.adaugaPersonaj(make_unique<Arcas>("Legolas", 85, 22, 100, 90, 15));
    arena.adaugaPersonaj(make_unique<Arcas>("Hawkeye", 95, 20, 101, 85, 20));
    arena.adaugaPersonaj(make_unique<Arcas>("Shadow", 70, 28, 102, 95, 25));
    arena.adaugaPersonaj(make_unique<Arcas>("Ranger", 110, 17, 103, 80, 10));

    cout << "======WELCOME=====" << '\n';
    cout << '\n';
    cout << "======ARENA OF LEGENDS=====" << '\n';
    cout << '\n';
    cout << '\n';
    cout << "=====Alege Legenda=====" << '\n';
    cout << '\n';
    cout << "1)     Razaboinic" << '\n';
    cout << "2)     Mag" << '\n';
    cout << "3)     Arcas" << '\n';
    int alegere;
    cin >> alegere;

    switch (alegere)
    {
    case 1:
        cout << "===== RAZBOINICI =====\n";
        for (int i = 0; i < 4; i++)
        {
            arena.getPersonaj(i).afisare(cout);
            cout << '\n';
        }
        break;

    case 2:
        cout << "===== MAGI =====\n";
        for (int i = 4; i < 8; i++)
        {
            arena.getPersonaj(i).afisare(cout);
            cout << '\n';
        }
        break;

    case 3:
        cout << "===== ARCASI =====\n";
        for (int i = 8; i < 12; i++)
        {
            arena.getPersonaj(i).afisare(cout);
            cout << '\n';
        }
        break;

    default:
        cout << "Optiune invalida!\n";
        break;
    }
    int idAles1;
    Personaj *personajAles = nullptr;

    cout << "Introdu ID-ul personajului: ";
    cin >> idAles1;

    for (int i = 0; i < 12; i++)
    {
        if (arena.getPersonaj(i).getId() == idAles1)
        {
            personajAles = &arena.getPersonaj(i);
            break;
        }
    }

    if (personajAles != nullptr)
    {
        cout << "Ai ales:\n";
        personajAles->afisare(cout);
    }
    else
    {
        cout << "ID invalid!\n";
    }
    cout << "=====Alege Legenda =====" << '\n';
    cout << '\n';
    cout << "1)     Razaboinic" << '\n';
    cout << "2)     Mag" << '\n';
    cout << "3)     Arcas" << '\n';
    int alegere2;
    cin >> alegere2;

    switch (alegere2)
    {
    case 1:
        cout << "===== RAZBOINICI =====\n";
        for (int i = 0; i < 4; i++)
        {
            arena.getPersonaj(i).afisare(cout);
            cout << '\n';
        }
        break;

    case 2:
        cout << "===== MAGI =====\n";
        for (int i = 4; i < 8; i++)
        {
            arena.getPersonaj(i).afisare(cout);
            cout << '\n';
        }
        break;

    case 3:
        cout << "===== ARCASI =====\n";
        for (int i = 8; i < 12; i++)
        {
            arena.getPersonaj(i).afisare(cout);
            cout << '\n';
        }
        break;

    default:
        cout << "Optiune invalida!\n";
        break;
    }
    int idAles2;
    Personaj *personajAles2 = nullptr;

    cout << "Introdu ID-ul personajului: ";
    cin >> idAles2;

    for (int i = 0; i < 12; i++)
    {
        if (arena.getPersonaj(i).getId() == idAles2)
        {
            personajAles2 = &arena.getPersonaj(i);
            break;
        }
    }

    if (personajAles2 != nullptr)
    {
        cout << "Ai ales:\n";
        personajAles2->afisare(cout);
    }
    else
    {
        cout << "ID invalid!\n";
    }

    Statistici s1{0, 0};
    Statistici s2{0, 0};

    string numeJucator1;
    string numeJucator2;

    cout << "Introdu numele primului jucator: ";
    if (!getline(cin >> ws, numeJucator1))
    {
        return 1;
    }

    cout << "Introdu numele celui de-al doilea jucator: ";
    if (!getline(cin >> ws, numeJucator2))
    {
        return 1;
    }

    Player j1{numeJucator1, 0, s1};
    Player j2{numeJucator2, 1, s2};

    Duel d1{*personajAles, *personajAles2, j1, j2};

    for (int i = 0; i < 100 && d1.esteActiv(); i++)
    {
        cout << "\n========== RUNDA "
             << d1.getnrrunda()
             << " ==========\n";

        // MODIFICARE: Daca se inchide intrarea in timpul turei, duelul se opreste.
        if (!d1.simuleazaRunda())
        {
            cout << "\nDuel intrerupt.\n";
            return 1;
        }
        cout << '\n';

        personajAles->afiseazaBaraViata();
        personajAles2->afiseazaBaraViata();

        cout << '\n';
    }
    // MODIFICARE: Daca ambii jucatori rezista 100 de runde, duelul e remiza.
    if (d1.esteActiv())
    {
        cout << "Remiza dupa 100 de runde.\n";
    }
    else if (personajAles->esteViu())
    {
        cout << "========castigatorul este========" << '\n';
        personajAles->afisare(cout);
    }
    else
    {
        cout << "========castigatorul este========" << '\n';
        personajAles2->afisare(cout);
    }

    cout << "\n=== STATISTICI JUCATORI ===\n";
    cout << j1 << '\n';
    cout << j2 << '\n';

    return 0;
}
