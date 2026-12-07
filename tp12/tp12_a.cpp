#include <iostream>
#include <string>
#include <utility>

class Personne {
public:
    explicit Personne(std::string nom)
        : nom_{std::move(nom)} {
        std::cout << "Personne(" << nom_ << ")\n";
    }

    const std::string& nom() const { return nom_; }

private:
    std::string nom_;
};

class Etudiant : public Personne {
public:
    Etudiant(std::string nom, std::string matricule)
        : Personne{std::move(nom)}, matricule_{std::move(matricule)} {
        std::cout << "Etudiant(" << matricule_ << ")\n";
    }

    const std::string& matricule() const { return matricule_; }

private:
    std::string matricule_;
};

class Employe : public Personne {
public:
    Employe(std::string nom, long long indemnite)
        : Personne{std::move(nom)}, indemnite_{indemnite} {
        std::cout << "Employe(" << indemnite_ << " F)\n";
    }

    long long indemnite() const { return indemnite_; }

private:
    long long indemnite_;
};

class Moniteur : public Etudiant, public Employe {
public:
    Moniteur(const std::string& nom, std::string matricule, long long indemnite,
             std::string ue)
        : Etudiant{nom, std::move(matricule)}, Employe{nom, indemnite},
          ueEncadree_{std::move(ue)} {
        std::cout << "Moniteur(" << ueEncadree_ << ")\n";
    }

private:
    std::string ueEncadree_;
};

int main() {
    Moniteur m{"Garba", "UIN-2026-042", 45000, "INF201"};
    std::cout << "sizeof(Moniteur) = " << sizeof(Moniteur) << '\n';
    // std::cout << m.nom() << '\n';
    return 0;
}
