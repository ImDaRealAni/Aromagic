#pragma once

#include <cstdint>

#include "Element.hpp"
#include "Math.hpp"

// Base code for creating a uniquely identifiable atom.
class Atom
{
private:
    uint64_t m_uid;
    Element m_element;
    Vector3D m_position;

public:
    Atom(uint64_t uid, Element element, Vector3D position = {})
        : m_uid(uid), m_element(element), m_position(position) {}

    [[nodiscard]] uint64_t GetUID() const { return m_uid; }
    [[nodiscard]] Element GetElement() const { return m_element; }

    [[nodiscard]] Vector3D GetPosition() const { return m_position; }

    void SetPosition(const Vector3D& new_pos) { m_position = new_pos; }
    void SetPosition(double x, double y, double z = 0.0) { m_position = Vector3D(x, y, z); }
};