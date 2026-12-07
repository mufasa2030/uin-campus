#include <iostream>
#include <optional>
#include <string>
#include <utility>

class Personne {
public:
    explicit Personne(std::string nom)
        : nom_{std::move(nom)} {}

    const std::string& nom() const { return nom_; }

private:
    std::string nom_;
};

struct ContratMonitorat {
    long long indemnite;
    std::string ueEncadree;
};

class Etudiant : public Personne {
public:
    Etudiant(std::string nom, std::string matricule)
        : Personne{std::move(nom)}, matricule_{std::move(matricule)} {}

    const std::string& matricule() const { return matricule_; }

    void signerContrat(ContratMonitorat contrat) {
        monitorat_ = std::move(contrat);
    }

    void terminerContrat() {
        monitorat_.reset();
    }

    bool estMoniteur() const {
        return monitorat_.has_value();
    }

    const std::optional<ContratMonitorat>& monitorat() const {
        return monitorat_;
    }

private:
    std::string matricule_;
    std::optional<ContratMonitorat> monitorat_;
};

int main() {
    Etudiant e{"Garba", "UIN-2026-042"};
    e.signerContrat(ContratMonitorat{45000, "INF201"});

    if (e.estMoniteur()) {
        std::cout << e.nom() << " encadre " << e.monitorat()->ueEncadree
                  << " pour " << e.monitorat()->indemnite << " F\n";
    }

    e.terminerContrat();
    std::cout << "Apres fin du contrat, estMoniteur = " << e.estMoniteur() << '\n';
    return 0;
}
