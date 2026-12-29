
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

            std::cout
                << "1. New Document\n"
                << "2. Open Document\n"
                << "3. View Document\n"
                << "4. Add Line\n"
                << "5. Edit Line\n"
                << "6. Delete Line\n"
                << "7. Save\n"
                << "8. Save As\n"
                << "9. Exit\n"
                << "10. Find Text\n";

            int choice = number("Choice: ", 1, 10);

            if (choice == 9) {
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

            case 10:
                app.findText();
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
