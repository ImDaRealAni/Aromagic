#pragma once

#include "Atom.hpp"
#include "Element.hpp"

// Bond Order Enum Class to describe the different types of covalent bond pairings.
enum class BondOrder : uint8_t
{
    Single = 1, Double = 2, Triple = 3, Aromatic = 4
};

// Bond Class to be initialized for each bond between two atoms.
class Bond
{
private:
    uint64_t m_uid;
    Atom* m_atom1;
    Atom* m_atom2;
    BondOrder m_order;

public:
    Bond(uint64_t uid, Atom* a1, Atom* a2, BondOrder order)
        : m_uid(uid), m_atom1(a1), m_atom2(a2), m_order(order) {}

    [[nodiscard]] uint64_t GetUID() const { return m_uid; }
    [[nodiscard]] Atom* GetFirstAtom() const { return m_atom1; }
    [[nodiscard]] Atom* GetSecondAtom() const { return m_atom2; }
    [[nodiscard]] BondOrder GetOrder() const { return m_order; }
};