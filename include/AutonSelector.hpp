#ifndef AUTONSELECTOR_HPP
#define AUTONSELECTOR_HPP

#include "main.h"
#include <string>
#include <vector>


// Selector types and method declarations. See src/AutonSelector.cpp for behavior.
class button
{
public:
    double x;
    double y;
    double x2;
    double y2;
    std::string nextPage = "none";
    button(double x, double y, double x2, double y2, std::string nextPage = "none");
    bool isPressed(pros::screen_touch_status_s_t touch);
};

struct screenElement
{
    std::string name;
    pros::Color color = pros::Color::black;
    double x;
    double y;
    double x2 = 0;
    double y2 = 0;
    double radius = 0;
    pros::text_format_e_t textFormat = pros::text_format_e_t::E_TEXT_MEDIUM_CENTER;
    std::string text = "";
};

struct autonomousRoute
{
    std::string teamColor;
    std::string name;
    std::string description;
    void (*autonFunction)();
};

class page
{
public:
    std::string name;
    std::vector<screenElement> elements;
    std::vector<button> buttons;
    std::vector<bool> traits;
    page(std::string name, std::vector<bool> traits, std::vector<screenElement> elements = {}, std::vector<button> buttons = {});
    void addElement(screenElement element);
    void draw();
    std::string checkButtons(pros::screen_touch_status_s_t touch);
};



class AutonSelector
{
public:
    std::vector<autonomousRoute> autonomousRoutes;
    AutonSelector();
    void start();
    void runAuton();
    void setSkillsAuton(autonomousRoute auton);
    void setAutons(std::vector<autonomousRoute> autons);
    bool isRedTeam();
    bool isSkills();
    bool exit();

private:
    bool exitCode = false;
    std::vector<page> pages;
    autonomousRoute autonSkills;
    page currentPage;

    /**
     * Defaults to red team if no auton selected
     * @returns boolean - true = Red, false = Blue
     */
    void drawPage(std::string pageName);
    void handleTouch(pros::screen_touch_status_s_t touch);
    void autonSelectorF();
};

#endif