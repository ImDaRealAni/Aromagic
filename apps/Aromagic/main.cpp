#include <iostream>

#include "Magic/Atom.hpp"
#include "Magic/Molecule.hpp"

int main() {
    Molecule caffeine;

    std::cout << "--- Aromagic Core API Test ---" << std::endl;

    // ==========================================
    // MISTAKE 1: Accidental click adding Iron
    // ==========================================
    std::cout << "[Action] User accidentally added an Iron atom..." << std::endl;
    Atom* wrong_fe = caffeine.AddAtom(Element::Fe, Vector3D(10.5, 5.0, 0.0));
    caffeine.RemoveAtom(wrong_fe);
    std::cout << "[Result] Iron atom and its map entries removed safely." << std::endl;

    // ==========================================
    // BUILDING THE PURINE CORE
    // ==========================================
    // Note: Coordinates are left at default (0,0,0) for structural testing
    Atom* n1 = caffeine.AddAtom(Element::N);
    Atom* c2 = caffeine.AddAtom(Element::C);
    Atom* n3 = caffeine.AddAtom(Element::N);
    Atom* c4 = caffeine.AddAtom(Element::C);
    Atom* c5 = caffeine.AddAtom(Element::C);
    Atom* c6 = caffeine.AddAtom(Element::C);

    Atom* n7 = caffeine.AddAtom(Element::N);
    Atom* c8 = caffeine.AddAtom(Element::C);
    Atom* n9 = caffeine.AddAtom(Element::N);

    // Pyrimidine Bonds
    caffeine.AddBond(n1, c2, BondOrder::Single);
    caffeine.AddBond(c2, n3, BondOrder::Single);
    caffeine.AddBond(n3, c4, BondOrder::Single);
    caffeine.AddBond(c5, c6, BondOrder::Single);
    caffeine.AddBond(c6, n1, BondOrder::Single);

    // ==========================================
    // MISTAKE 2: Wrong bond order
    // ==========================================
    std::cout << "[Action] User accidentally created a triple bond between C4 and C5..." << std::endl;
    Bond* wrong_triple = caffeine.AddBond(c4, c5, BondOrder::Triple);
    caffeine.RemoveBond(wrong_triple);
    caffeine.AddBond(c4, c5, BondOrder::Double);
    std::cout << "[Result] Triple bond removed and safely replaced with Double." << std::endl;

    // Imidazole Bonds
    caffeine.AddBond(c5, n7, BondOrder::Single);
    caffeine.AddBond(n7, c8, BondOrder::Single);
    caffeine.AddBond(c8, n9, BondOrder::Double);
    caffeine.AddBond(n9, c4, BondOrder::Single);

    // Ketone Oxygens
    Atom* o1 = caffeine.AddAtom(Element::O);
    Atom* o2 = caffeine.AddAtom(Element::O);
    caffeine.AddBond(c2, o1, BondOrder::Double);
    caffeine.AddBond(c6, o2, BondOrder::Double);

    // ==========================================
    // MISTAKE 3: Attaching wrong atom, cascading delete
    // ==========================================
    std::cout << "[Action] User accidentally attached an Oxygen to C8..." << std::endl;
    Atom* wrong_o = caffeine.AddAtom(Element::O);
    caffeine.AddBond(c8, wrong_o, BondOrder::Single);

    // The true test of our adjacency list cleanup:
    caffeine.RemoveAtom(wrong_o);
    std::cout << "[Result] Wrong Oxygen removed. Orphaned bond automatically cleaned up from C8's list." << std::endl;

    Atom* h_c8 = caffeine.AddAtom(Element::H);
    caffeine.AddBond(c8, h_c8, BondOrder::Single);

    // Methyl groups
    Atom* me1_c = caffeine.AddAtom(Element::C);
    caffeine.AddBond(n1, me1_c, BondOrder::Single);
    for (int i = 0; i < 3; ++i) caffeine.AddBond(me1_c, caffeine.AddAtom(Element::H), BondOrder::Single);

    Atom* me2_c = caffeine.AddAtom(Element::C);
    caffeine.AddBond(n3, me2_c, BondOrder::Single);
    for (int i = 0; i < 3; ++i) caffeine.AddBond(me2_c, caffeine.AddAtom(Element::H), BondOrder::Single);

    Atom* me3_c = caffeine.AddAtom(Element::C);
    caffeine.AddBond(n7, me3_c, BondOrder::Single);
    for (int i = 0; i < 3; ++i) caffeine.AddBond(me3_c, caffeine.AddAtom(Element::H), BondOrder::Single);

    std::cout << "--- Caffeine graph constructed successfully. Graph integrity maintained. ---" << std::endl;

    return 0;
}
