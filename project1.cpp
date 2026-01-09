#include <GL/glut.h>
#include <cmath>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <sstream>


const float PI = 3.14159265358979323846f;

struct Element {
    const char* symbol;
    float r, g, b;
};

Element elements[20] = {
    {"H", 1.0f, 1.0f, 1.0f}, {"He", 0.85f, 1.0f, 1.0f},
    {"Li", 0.8f, 0.5f, 1.0f}, {"Be", 0.76f, 1.0f, 0.0f},
    {"B", 1.0f, 0.7f, 0.7f}, {"C", 0.3f, 0.3f, 0.3f},
    {"N", 0.2f, 0.2f, 1.0f}, {"O", 1.0f, 0.5f, 0.5f},
    {"F", 0.6f, 1.0f, 0.6f}, {"Ne", 1.0f, 0.4f, 0.8f},
    {"Na", 0.67f, 0.36f, 0.95f}, {"Mg", 0.54f, 1.0f, 0.0f},
    {"Al", 0.5f, 0.5f, 0.5f}, {"Si", 1.0f, 0.6f, 0.6f},
    {"P", 1.0f, 0.5f, 0.0f}, {"S", 1.0f, 1.0f, 0.2f},
    {"Cl", 0.2f, 1.0f, 0.2f}, {"Ar", 0.5f, 0.8f, 1.0f},
    {"K", 0.56f, 0.25f, 0.83f}, {"Ca", 0.24f, 1.0f, 0.0f}
};

std::map<std::string, std::string> elementType = {
    {"H", "nonmetal"}, {"He", "noble gas"}, {"Li", "metal"}, {"Be", "metal"},
    {"B", "metalloid"}, {"C", "nonmetal"}, {"N", "nonmetal"}, {"O", "nonmetal"},
    {"F", "halogen"}, {"Ne", "noble gas"}, {"Na", "metal"}, {"Mg", "metal"},
    {"Al", "metal"}, {"Si", "metalloid"}, {"P", "nonmetal"}, {"S", "nonmetal"},
    {"Cl", "halogen"}, {"Ar", "noble gas"}, {"K", "metal"}, {"Ca", "metal"}
};

std::map<char, int> keyToElement = {
    {'A', 0}, {'B', 1}, {'C', 2}, {'D', 3}, {'E', 4},
    {'F', 5}, {'G', 6}, {'H', 7}, {'I', 8}, {'J', 9},
    {'K', 10}, {'L', 11}, {'M', 12}, {'N', 13}, {'O', 14},
    {'P', 15}, {'Q', 16}, {'R', 17}, {'S', 18}, {'T', 19}
};

std::map<std::string, std::pair<std::string, std::string>> validReactions = {
    {"H_O", {"2H + O = H2O", "H2O is formed due to 2 cations (+1 H) and 1 anion (-2 O)."}},
    {"Na_Cl", {"Na + Cl = NaCl", "NaCl is formed due to 1 cation (+1 Na) and 1 anion (-1 Cl)."}},
    {"C_O", {"C + O2 = CO2", "CO2 is formed due to 1 cation (+4 C) and 2 anions (-2 O)."}},
    {"N_H", {"N + 3H = NH3", "NH3 is formed due to 1 cation (-3 N) and 3 anions (+1 H)."}},
    {"Ca_Cl", {"Ca + 2Cl = CaCl2", "CaCl2 is formed due to 1 cation (+2 Ca) and 2 anions (-1 Cl)."}},
    {"K_Cl", {"K + Cl = KCl", "KCl is formed due to 1 cation (+1 K) and 1 anion (-1 Cl)."}},
    {"Mg_O", {"Mg + O = MgO", "MgO is formed due to 1 cation (+2 Mg) and 1 anion (-2 O)."}},
    {"Li_F", {"Li + F = LiF", "LiF is formed due to 1 cation (+1 Li) and 1 anion (-1 F)."}},
    {"Li_O", {"2Li + O = Li2O", "Li2O is formed due to 2 cations (+1 Li) and 1 anion (-2 O)."}},
    {"Na_O", {"2Na + O = Na2O", "Na2O is formed due to 2 cations (+1 Na) and 1 anion (-2 O)."}},
    {"Mg_Cl", {"Mg + 2Cl = MgCl2", "MgCl2 is formed due to 1 cation (+2 Mg) and 2 anions (-1 Cl)."}},
    {"Al_O", {"2Al + 3O = Al2O3", "Al2O3 is formed due to 2 cations (+3 Al) and 3 anions (-2 O)."}},
    {"Si_O", {"Si + 2O = SiO2", "SiO2 is formed due to 1 cation (+4 Si) and 2 anions (-2 O)."}},
    {"P_O", {"4P + 5O2 = P4O10", "P4O10 is formed due to 4 cations (+5 P) and 10 anions (-2 O)."}},
    {"S_O", {"S + O2 = SO2", "SO2 is formed due to 1 cation (+4 S) and 2 anions (-2 O)."}},
    {"Cl_H", {"Cl + H = HCl", "HCl is formed due to 1 cation (+1 H) and 1 anion (-1 Cl)."}},
    {"K_O", {"2K + O = K2O", "K2O is formed due to 2 cations (+1 K) and 1 anion (-2 O)."}},
    {"Ca_O", {"Ca + O = CaO", "CaO is formed due to 1 cation (+2 Ca) and 1 anion (-2 O)."}}
};


int selected1 = -1, selected2 = -1;
std::string result = "", validity = "", explanation = "";


void drawCircleGradient(float cx, float cy, float radius, Element e, int segments = 100) {
    // --- Draw soft shadow below the atom ---
    float shadowOffsetY = -radius * 1.0f;  // Slightly downward
    float shadowRadius = radius * 1.05f;   // Slightly bigger than atom
    float shadowAlpha = 0.25f;             // Transparency of shadow

    glBegin(GL_TRIANGLE_FAN);
    glColor4f(0.2f, 0.2f, 0.2f, shadowAlpha); // Center of shadow
    glVertex2f(cx, cy + shadowOffsetY);
    for (int i = 0; i <= segments; ++i) {
        float angle = 2 * PI * i / segments;
        float x = cosf(angle);
        float y = sinf(angle);
        glColor4f(0.2f, 0.2f, 0.2f, 0.0f); // Edges fade out
        glVertex2f(cx + shadowRadius * x, cy + shadowOffsetY + shadowRadius * y * 0.5f); // Flatten ellipse
    }
    glEnd();

    // --- Main shaded atom ---
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(
        std::min(e.r * 1.2f, 1.0f),
        std::min(e.g * 1.2f, 1.0f),
        std::min(e.b * 1.2f, 1.0f)
    );
    glVertex2f(cx, cy);

    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * PI * i / segments;
        float x = cosf(angle);
        float y = sinf(angle);

        // Fake lighting
        float lightDot = (-0.7f * x + 0.7f * y);
        float brightness = 0.5f + 0.5f * std::max(lightDot, 0.0f);
        float radialFalloff = 0.8f + 0.2f * y;

        float r = std::min(e.r * brightness * radialFalloff, 1.0f);
        float g = std::min(e.g * brightness * radialFalloff, 1.0f);
        float b = std::min(e.b * brightness * radialFalloff, 1.0f);

        glColor3f(r, g, b);
        glVertex2f(cx + radius * x, cy + radius * y);
    }
    glEnd();

    // --- Specular highlight (shiny glint) ---
    float highlightX = cx - radius * 0.4f;
    float highlightY = cy + radius * 0.4f;
    float highlightRadius = radius * 0.15f;

    glBegin(GL_TRIANGLE_FAN);
    glColor4f(1.0f, 1.0f, 1.0f, 0.6f);
    glVertex2f(highlightX, highlightY);
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * PI * i / segments;
        float x = cosf(angle);
        float y = sinf(angle);
        glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
        glVertex2f(highlightX + highlightRadius * x, highlightY + highlightRadius * y);
    }
    glEnd();

    // --- Thin border outline ---
    glColor3f(0, 0, 0);
    glLineWidth(1);  // Thinner border
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= segments; i++) {
        float angle = 2 * PI * i / segments;
        glVertex2f(cx + radius * cosf(angle), cy + radius * sinf(angle));
    }
    glEnd();

}
void drawText(float x, float y, const char* text) {
    glRasterPos2f(x, y);
    for (int i = 0; text[i]; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}

void drawRectangle(float x, float y, float width, float height) {
    glBegin(GL_QUADS);
    glVertex2f(x - width / 2, y - height / 2);
    glVertex2f(x + width / 2, y - height / 2);
    glVertex2f(x + width / 2, y + height / 2);
    glVertex2f(x - width / 2, y + height / 2);
    glEnd();
}


void drawElementBox() {
    // Blue filled rectangle
    glColor3f(0.0f, 0.0f, 1.0f); // Blue fill
    glBegin(GL_QUADS);
    glVertex2f(-0.97f, 0.95f);  // Top-left
    glVertex2f(0.97f, 0.95f);   // Top-right
    glVertex2f(0.97f, 0.35f);   // Bottom-right
    glVertex2f(-0.97f, 0.35f);  // Bottom-left
    glEnd();

    // Black border
    glColor3f(0.0f, 0.0f, 0.0f); // Black
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-0.97f, 0.95f);  // Top-left
    glVertex2f(0.97f, 0.95f);   // Top-right
    glVertex2f(0.97f, 0.35f);   // Bottom-right
    glVertex2f(-0.97f, 0.35f);  // Bottom-left
    glEnd();
}

void drawEquationBox() {
    float left = -0.95f, right = 0.95f, top = 0.28f, bottom = -0.28f;

    glColor3f(0.95f, 0.8f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(left, top); glVertex2f(right, top);
    glVertex2f(right, bottom); glVertex2f(left, bottom);
    glEnd();

    glColor3f(0, 0, 0);
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glVertex2f(left, top); glVertex2f(right, top);
    glVertex2f(right, bottom); glVertex2f(left, bottom);
    glEnd();

    float equationY = 0.15f;
    float lineStartX = -0.85f;

    if (result.empty()) {
        std::string sym1 = (selected1 >= 0) ? elements[selected1].symbol : "__";
        std::string sym2 = (selected2 >= 0) ? elements[selected2].symbol : "__";
        std::string preview = "Select two elements to check for a reaction between them:   " + sym1 + "  +  " + sym2;
        drawText(lineStartX, equationY, preview.c_str());
    }
    else {
        drawText(lineStartX, equationY, result.c_str());
    }


    if (explanation.empty()) {
        drawText(lineStartX, 0.0f, "");
    }
    else {
        // Wrap explanation every ~80 characters by splitting words
        std::istringstream iss(explanation);
        std::string word, line;
        float y = -0.02f;
        const float lineHeight = 0.07f;  // Vertical distance between lines
        const int maxLines = 5;  // Maximum number of lines before cutting off

        int lineCount = 0;
        while (iss >> word) {
            if (line.length() + word.length() + 1 > 80) {
                drawText(lineStartX, y, line.c_str());
                line = word;
                y -= lineHeight;
                lineCount++;
                if (lineCount >= maxLines) {
                    drawText(lineStartX, y, "...");
                    break;
                }
            }
            else {
                if (!line.empty()) line += " ";
                line += word;
            }
        }
        if (!line.empty() && lineCount < maxLines) {
            drawText(lineStartX, y, line.c_str());
        }
    }
}


void drawBondLine(float x1, float y1, float x2, float y2) {
    glEnable(GL_LINE_STIPPLE);                  // Enable dashed lines
    glLineStipple(1, 0x00FF);                    // Dash pattern (hex 00FF = dashed)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glLineWidth(3.5f);                           // Thinner for a dashed look
    glColor4f(0.4f, 0.4f, 0.4f, 0.7f);           // Slightly darker gray (was 0.5f)

    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();

    glDisable(GL_BLEND);
    glDisable(GL_LINE_STIPPLE);                 // Clean up
}



void drawVisualBox() {
    float left = -0.95f, right = 0.95f, top = -0.4f, bottom = -0.95f;
    glColor3f(1.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(left, top); glVertex2f(right, top);
    glVertex2f(right, bottom); glVertex2f(left, bottom);
    glEnd();

    glColor3f(0, 0, 0);
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glVertex2f(left, top); glVertex2f(right, top);
    glVertex2f(right, bottom); glVertex2f(left, bottom);
    glEnd();

    float centerY = (top + bottom) / 2;
    float atomRadius = 0.06f;

    if (selected1 >= 0 && selected2 >= 0 && validity == "valid") {
        std::string combo = std::string(elements[selected1].symbol) + "_" + elements[selected2].symbol;
        if (validReactions.find(combo) == validReactions.end()) {
            combo = std::string(elements[selected2].symbol) + "_" + elements[selected1].symbol;
        }
        std::string equation = validReactions[combo].first;
        std::string product = equation.substr(equation.find('=') + 1);
        product.erase(remove_if(product.begin(), product.end(), isspace), product.end());

        std::map<std::string, std::vector<std::pair<float, float>>> layouts = {
            {"H2O", {{-0.15f, 0.15f}, {0.15f, 0.15f}, {0.0f, 0.0f}}},
            {"CO2", {{-0.2f, 0.0f}, {0.0f, 0.0f}, {0.2f, 0.0f}}},
            {"NH3", {{-0.15f, 0.18f}, {0.15f, 0.18f}, {0.0f, 0.28f}, {0.0f, 0.0f}}},
            {"NaCl", {{-0.07f, 0.0f}, {0.07f, 0.0f}}},
            {"CaCl2", {{-0.2f, 0.0f}, {0.0f, 0.0f}, {0.2f, 0.0f}}},
            {"Li2O", {{-0.15f, 0.0f}, {0.0f, 0.15f}, {0.15f, 0.0f}}},
            {"Na2O", {{-0.15f, 0.0f}, {0.0f, 0.15f}, {0.15f, 0.0f}}},
            {"MgCl2", {{-0.2f, 0.0f}, {0.0f, 0.0f}, {0.2f, 0.0f}}},
            {"Al2O3", {{-0.3f, 0.1f}, {-0.15f, 0.0f}, {0.0f, 0.1f}, {0.15f, 0.0f}, {0.3f, 0.1f}}},
            {"SiO2", {{-0.15f, 0.0f}, {0.0f, 0.15f}, {0.15f, 0.0f}}},
            {"SO2", {{-0.15f, 0.0f}, {0.0f, 0.15f}, {0.15f, 0.0f}}},
            {"HCl", {{-0.07f, 0.0f}, {0.07f, 0.0f}}},
            {"K2O", {{-0.15f, 0.0f}, {0.0f, 0.15f}, {0.15f, 0.0f}}},
            {"CaO", {{-0.07f, 0.0f}, {0.07f, 0.0f}}}
        };

        std::map<std::string, std::vector<std::string>> atomsMap = {
            {"H2O", {"H", "H", "O"}},
            {"CO2", {"O", "C", "O"}},
            {"NH3", {"H", "H", "H", "N"}},
            {"NaCl", {"Na", "Cl"}},
            {"CaCl2", {"Cl", "Ca", "Cl"}},
            {"Li2O", {"Li", "O", "Li"}},
            {"Na2O", {"Na", "O", "Na"}},
            {"MgCl2", {"Cl", "Mg", "Cl"}},
            {"Al2O3", {"O", "Al", "O", "Al", "O"}},
            {"SiO2", {"O", "Si", "O"}},
            {"SO2", {"O", "S", "O"}},
            {"HCl", {"H", "Cl"}},
            {"K2O", {"K", "O", "K"}},
            {"CaO", {"Ca", "O"}}
        };

        std::map<std::string, std::vector<std::pair<int, int>>> bondMap = {
            {"H2O", {{2, 0}, {2, 1}}},
            {"CO2", {{1, 0}, {1, 2}}},
            {"NH3", {{3, 0}, {3, 1}, {3, 2}}},
            {"NaCl", {{0, 1}}},
            {"CaCl2", {{1, 0}, {1, 2}}},
            {"Li2O", {{1, 0}, {1, 2}}},
            {"Na2O", {{1, 0}, {1, 2}}},
            {"MgCl2", {{1, 0}, {1, 2}}},
            {"Al2O3", {{0, 1}, {1, 2}, {2, 3}, {3, 4}}},
            {"SiO2", {{1, 0}, {1, 2}}},
            {"SO2", {{1, 0}, {1, 2}}},
            {"HCl", {{0, 1}}},
            {"K2O", {{1, 0}, {1, 2}}},
            {"CaO", {{0, 1}}}
        };

        if (layouts.count(product) && atomsMap.count(product)) {
            const auto& layout = layouts[product];
            const auto& atoms = atomsMap[product];

            std::vector<std::pair<float, float>> finalPositions;
            std::vector<const Element*> elementRefs;

            // Step 1: compute positions and store them
            for (size_t i = 0; i < atoms.size(); ++i) {
                auto it = std::find_if(elements, elements + 20, [&](Element e) {
                    return e.symbol == atoms[i];
                    });
                if (it != elements + 20) {
                    float x = layout[i].first;
                    float y = layout[i].second + centerY - 0.05f;
                    finalPositions.push_back({ x, y });
                    elementRefs.push_back(it);
                }
            }

            // Step 2: draw bond lines behind atoms
            if (bondMap.count(product)) {
                for (const auto& pair : bondMap[product]) {
                    int i = pair.first, j = pair.second;
                    drawBondLine(
                        finalPositions[i].first, finalPositions[i].second,
                        finalPositions[j].first, finalPositions[j].second
                    );
                }
            }

            // Step 3: draw atoms and labels on top
            for (size_t i = 0; i < finalPositions.size(); ++i) {
                float x = finalPositions[i].first;
                float y = finalPositions[i].second;
                drawCircleGradient(x, y, atomRadius, *elementRefs[i]);
                drawText(x - 0.015f, y + 0.07f, atoms[i].c_str());
            }
        }
    }
    else if (validity == "invalid") {
        drawText(-0.2f, centerY, "Invalid Reaction");
    }
}




void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glColor3f(0, 0, 0);
    glLineWidth(5);
    glBegin(GL_LINES);
    glVertex2f(-1.0f, 0.333f); glVertex2f(1.0f, 0.333f);
    glVertex2f(-1.0f, -0.333f); glVertex2f(1.0f, -0.333f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.8f, 0.9f, 1.0f); // Top
    glVertex2f(-1.0f, 1.0f); glVertex2f(1.0f, 1.0f);
    glVertex2f(1.0f, 0.333f); glVertex2f(-1.0f, 0.333f);
    glColor3f(1.0f, 1.0f, 0.8f); // Middle
    glVertex2f(-1.0f, 0.333f); glVertex2f(1.0f, 0.333f);
    glVertex2f(1.0f, -0.333f); glVertex2f(-1.0f, -0.333f);
    glColor3f(1.0f, 0.85f, 0.9f); // Bottom
    glVertex2f(-1.0f, -0.333f); glVertex2f(1.0f, -0.333f);
    glVertex2f(1.0f, -1.0f); glVertex2f(-1.0f, -1.0f);
    glEnd();
    drawElementBox();
    drawEquationBox();  // Middle section
    drawVisualBox();    // Bottom section

    int cols = 10;
    float startX = -0.9f, startY = 0.8f, dx = 0.18f, dy = 0.3f, radius = 0.07f;
    int idx = 0;
    for (int r = 0; r < 2 && idx < 20; r++) {
        for (int c = 0; c < cols && idx < 20; c++) {
            float x = startX + c * dx;
            float y = startY - r * dy;


            drawCircleGradient(x, y, radius, elements[idx]);
            glColor3f(0, 0, 0);
            drawText(x - 0.02f, y - 0.02f, elements[idx].symbol);
            float keyBoxHeight = 0.06f, keyBoxWidth = 0.1f;
            float keyYPos = y - 0.12f;
            glColor3f(0.8f, 0.8f, 0.8f);
            drawRectangle(x, keyYPos, keyBoxWidth, keyBoxHeight);
            glColor3f(0, 0, 0);
            drawText(x - 0.025f, keyYPos - 0.02f, std::string(1, 'A' + idx).c_str());
            idx++;
        }
    }

    glutSwapBuffers();
}



void reshape(int width, int height) {
    if (height == 0) height = 1;
    int size = (width < height) ? width : height;
    glViewport((width - size) / 2, (height - size) / 2, size, size);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);
    glMatrixMode(GL_MODELVIEW);
}

void init() {
    glClearColor(1, 1, 1, 1);
}

void keyboard(unsigned char key, int x, int y) {
    char upper = toupper(key);
    if (keyToElement.find(upper) != keyToElement.end()) {
        int selected = keyToElement[upper];
        if (selected1 == -1) {
            selected1 = selected;
        }
        else if (selected2 == -1) {
            selected2 = selected;

            std::string key1 = std::string(elements[selected1].symbol) + "_" + elements[selected2].symbol;
            std::string key2 = std::string(elements[selected2].symbol) + "_" + elements[selected1].symbol;
            if (validReactions.count(key1)) {
                result = validReactions[key1].first;
                explanation = validReactions[key1].second;
                validity = "valid";
            }
            else if (validReactions.count(key2)) {
                result = validReactions[key2].first;
                explanation = validReactions[key2].second;
                validity = "valid";
            }
            else {
                std::string sym1 = elements[selected1].symbol;
                std::string sym2 = elements[selected2].symbol;
                std::string type1 = elementType[sym1];
                std::string type2 = elementType[sym2];

                if (type1 == "noble gas" && type2 == "noble gas") {
                    explanation = "Both " + sym1 + " and " + sym2 + " are noble gases and are chemically inert.";
                }
                else if (type1 == "noble gas") {
                    explanation = sym1 + " is a noble gas and is chemically inert.";
                }
                else if (type2 == "noble gas") {
                    explanation = sym2 + " is a noble gas and is chemically inert.";
                }
                else if (type1 == "metal" && type2 == "metal") {
                    explanation = "Metals like " + sym1 + " and " + sym2 + " typically do not form any stable compound";
                }
                else if (type1 == "nonmetal" && type2 == "nonmetal") {
                    explanation = "These nonmetals do not commonly form stable binary compounds.";
                }
                else {
                    explanation = "No known stable compound forms between " + sym1 + " and " + sym2 + ".";
                }

                result = "-";
                validity = "invalid";
            }
        }
        else {
            selected1 = selected2 = -1;
            result = "";
            explanation = "";
            validity = "";
        }
        glutPostRedisplay();
    }
}


int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Chemical Reaction Simulator - Top 20 Elements");

    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}




