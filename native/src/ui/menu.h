/* شاشات المرحلة الأولى: البداية واختيار الفريقين والإعدادات والاستراحة والنهاية */
#pragma once
namespace Menu { void draw(); bool open(); void down(float x, float y); void move(float x, float y); void up(float x, float y); void act(const char *name); bool back(); }
