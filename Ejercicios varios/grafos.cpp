#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>

struct Vertex {
    sf::CircleShape shape;
};

struct Edge {
    sf::Vertex line[2];
};

int main() {
    // Crear la ventana
    sf::RenderWindow window(sf::VideoMode(800, 600), "Proyecto de Grafos");
    
    std::vector<Vertex> vertices;
    std::vector<Edge> edges;    
    int selectedIndex = -1;  // -1 indica que no hay vértice seleccionado
    const float radius = 10.f;  // Radio para cada vértice

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            // Cerrar la ventana
            if (event.type == sf::Event::Closed)
                window.close();

            // Manejar click del mouse
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                // Obtener posición del click
                sf::Vector2f pos(event.mouseButton.x, event.mouseButton.y);

                // Verificar si se hizo click sobre algún vértice (detectar colisión)
                int clickedIndex = -1;
                for (int i = 0; i < vertices.size(); i++) {
                    sf::Vector2f center = vertices[i].shape.getPosition();
                    float distance = std::sqrt(std::pow(pos.x - center.x, 2) + std::pow(pos.y - center.y, 2));
                    if (distance <= radius) {
                        clickedIndex = i;
                        break;
                    }
                }
                
                // Si no se hizo click sobre un vértice, se crea uno nuevo
                if (clickedIndex == -1) {
                    Vertex v;
                    v.shape.setRadius(radius);
                    v.shape.setFillColor(sf::Color::Green);
                    // Ajuste para centrar el círculo en la posición clickeada
                    v.shape.setOrigin(radius, radius);
                    v.shape.setPosition(pos);
                    vertices.push_back(v);
                    
                    // Si había un vértice previamente seleccionado, se crea arista entre éste y el nuevo
                    if (selectedIndex != -1) { 
                        Edge e;
                        e.line[0] = sf::Vertex(vertices[selectedIndex].shape.getPosition(), sf::Color::White);
                        e.line[1] = sf::Vertex(pos, sf::Color::White);
                        edges.push_back(e);
                        // Deseleccionar
                        vertices[selectedIndex].shape.setFillColor(sf::Color::Green);
                        selectedIndex = -1;
                    }
                } 
                // Si se hizo click sobre algún vértice
                else {
                    // Si no hay ningún vértice seleccionado, se selecciona el clickeado
                    if (selectedIndex == -1) {
                        selectedIndex = clickedIndex;
                        vertices[clickedIndex].shape.setFillColor(sf::Color::Red); // Resaltar selección
                    } else {
                        // Si se clickea el mismo vértice, se cancela la selección
                        if (selectedIndex == clickedIndex) {
                            vertices[clickedIndex].shape.setFillColor(sf::Color::Green);
                            selectedIndex = -1;
                        } else {
                            // Se enlazan ambos vértices creando una arista
                            Edge e;
                            e.line[0] = sf::Vertex(vertices[selectedIndex].shape.getPosition(), sf::Color::White);
                            e.line[1] = sf::Vertex(vertices[clickedIndex].shape.getPosition(), sf::Color::White);
                            edges.push_back(e);
                            // Deseleccionar
                            vertices[selectedIndex].shape.setFillColor(sf::Color::Green);
                            selectedIndex = -1;
                        }
                    }
                }
            }
            
            // Manejar eliminación de vértice
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Delete && selectedIndex != -1) {
                    // Eliminar vértice seleccionado
                    // Nota: Luego de borrar un vértice, deberás
                    // actualizar/eliminar las aristas conectadas a él.
                    vertices.erase(vertices.begin() + selectedIndex);
                    // También debes recorrer el vector de edges y borrar aquellos que usan el vértice eliminado.
                    selectedIndex = -1;
                }
            }
        }

        // Dibujar sobre la ventana
        window.clear();   
        for (auto &edge : edges) {
            window.draw(edge.line, 2, sf::Lines);
        }
        for (auto &vertex : vertices) {
            window.draw(vertex.shape);
        }
        window.display();
    }
    return 0;
}

