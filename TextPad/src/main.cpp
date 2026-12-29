#include "TextEditor.hpp"
#include "Utils.hpp"
#include <iostream>

int main() {
    std::cout << "TextPad | Edit plain text, one line at a time.\n";
    TextEditor app;
    try {
        while (true) {
            std::cout << "\nTextPad  ---------------------------\n";
            app.status();
            std::cout << "1. New Document\n2. Open Document\n3. View "
                         "Document\n4. Add Line\n5. Edit Line\n6. Delete "
                         "Line\n7. Save\n8. Save As\n9. Find Text\n"
                         "10. Document Statistics\n11. Exit\n";
            int choice = number("Choice: ", 1, 11);
            if (choice == 11) {
                if (!app.mayDiscard())
                    continue;
                break;
            }
            switch (choice) {
            case 1:
                app.newDocument();
                break;
            case 2:
                app.open();
                break;
            case 3:
                app.view();
                break;
            case 4:
                app.append();
                break;
            case 5:
                app.edit();
                break;
            case 6:
                app.removeLine();
                break;
            case 7:
                app.save(false);
                break;
            case 8:
                app.save(true);
                break;
            case 9:
                app.findText();
                break;
            case 10:
                app.statistics();
                break;
            }
        }
    } catch (const EndInput &) {
        if (app.changed())
            std::cerr << "Unsaved edits lost at end of input.\n";
        std::cout << "Input ended.\n";
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    std::cout << "Session closed.\n";
}