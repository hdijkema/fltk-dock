#include <fltk_dock.h>
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Image_Surface.H>
#include <FL/Fl_PNG_Image.H>
#include <filesystem>
#include <chrono>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <cstring>
#include <FL/fl_draw.H>

namespace
{
void require(bool condition, const char *message)
{
    if (!condition)
        throw std::runtime_error(message);
}
struct Content : Fl_Box
{
    int &destroyed;
    Content(int &counter) : Fl_Box(0, 0, 200, 200, "Preserved content"), destroyed(counter) {}
    ~Content() override
    {
        ++destroyed;
    }
};
struct TestTabs : fltk_dock::Tabs
{
    using fltk_dock::Tabs::Tabs;
    int offset() const { return tab_offset; }
    int center(Fl_Widget &page)
    {
        tab_positions();
        const int index=find(&page);
        require(index<children(),"Tab label belongs to its strip");
        return x()+tab_pos[index]+tab_offset+tab_width[index]/2;
    }
};

// Exercise our own event handlers through FLTK's dispatcher; no operating-system input is injected.
// FLTK 1.4 exposes these event fields for its platform drivers; this test process owns all of them.
void mouse(Fl_Window &window, int event, int x, int y)
{
    Fl::e_x = x;
    Fl::e_y = y;
    Fl::e_x_root = window.x() + x;
    Fl::e_y_root = window.y() + y;
    Fl::e_keysym = FL_Button + FL_LEFT_MOUSE;
    Fl::e_state = event == FL_RELEASE ? 0 : FL_BUTTON1;
    Fl::e_clicks = 0;
    Fl::e_is_click = event == FL_PUSH;
    Fl::handle(event, &window);
}
} // namespace

int main(int argc, char **argv)
{
    try
    {
        Fl::lock();
        int destroyed = 0;
        {
            Fl_Double_Window window(1000, 700, "Docking contracts");
            auto *host = new fltk_dock::Host(0, 0, 1000, 700);
            auto *center = new Content(destroyed);
            host->center(*center);
            auto &a = host->add_panel("a", "Browser", *new Content(destroyed), fltk_dock::Side::Left, 220);
            auto &b = host->add_panel("b", "Queries", *new Content(destroyed), fltk_dock::Side::Right, 240);
            auto &c = host->add_panel("c", "History", *new Content(destroyed), fltk_dock::Side::Bottom, 180);
            int resized = 0;
            a.resize_callback([&] {
                ++resized;
                require(a.content().x() == a.x()+1 && a.content().y() == a.y()+28 &&
                        a.content().w() == a.w()-2 && a.content().h() == a.h()-29,
                        "Resize hook ran before content received its final bounds");
            });
            require(resized == 0, "Registering a resize hook emitted a notification");
            a.resize(a.x(),a.y(),a.w(),a.h());
            require(resized == 0, "Identical panel bounds emitted a notification");
            host->resize(0,0,1000,680);
            require(resized > 0, "Host geometry did not notify panel content");
            a.resize_callback({});
            const auto notifications = resized;
            host->resize(0,0,1000,700);
            require(resized == notifications, "Cleared resize hook was still called");
            window.end();
            window.resizable(host);
            require(center->w() == 530 && center->h() == 515, "Center receives remaining edge layout");
            host->tabify(c, b);
            require(b.parent() == c.parent() && dynamic_cast<fltk_dock::Tabs *>(b.parent()),
                    "Panels share FLTK tabs");
            require(center->h() == 700, "Tabbed panel no longer reserves a second strip");
            host->open(c, false);
            require(!c.is_open() && b.parent() != c.parent(),
                    "Hidden dock tab is removed from the tab strip");
            host->open(c);
            require(b.parent() == c.parent(), "Reopening returns a panel to its tab group");
            auto saved = host->save_layout();
            auto *content = &c.content();
            host->float_panel(c, 200, 150);
            require(c.is_floating() && c.window() != &window && &c.content() == content,
                    "Floating preserves content");
            host->dock(c, fltk_dock::Side::Top);
            require(!c.is_floating() && c.side() == fltk_dock::Side::Top && &c.content() == content,
                    "Redocking preserves content");
            host->restore_layout(saved);
            require(b.parent() == c.parent() && !c.is_floating(), "Restore recreates tabbed docking");
            auto invalid = saved;
            invalid[0].open = false;
            invalid[1].extent = -1;
            bool rejected = false;
            try
            {
                host->restore_layout(invalid);
            }
            catch (const std::invalid_argument &)
            {
                rejected = true;
            }
            require(rejected && a.is_open(), "Invalid restore is rejected before changing any panel");
            host->dock(a, fltk_dock::Side::Bottom);
            host->resize(0, 0, 700, 500);
            require(center->w() >= 180 && center->h() >= 120, "Resizing retains a usable central area");
            host->restore_layout(saved);
            host->resize(0, 0, 1000, 700);
            window.show();
            Fl::check();
            // A single child redraw must preserve every other panel/content pixel.
            a.content().copy_label("Only this content changed"); a.content().redraw(); Fl::flush();
            std::unique_ptr<Fl_RGB_Image> partial(fl_capture_window(&window,0,0,window.w(),window.h()));
            window.redraw(); Fl::flush();
            std::unique_ptr<Fl_RGB_Image> complete(fl_capture_window(&window,0,0,window.w(),window.h()));
            require(partial && complete && partial->data_w()==complete->data_w() && partial->data_h()==complete->data_h(),
                    "Cannot capture native dock damage fixture");
            const int bytes=partial->data_w()*partial->d();
            const int stride_a=partial->ld() ? partial->ld() : bytes, stride_b=complete->ld() ? complete->ld() : bytes;
            for(int y=0;y<partial->data_h();++y)
                require(!std::memcmp(partial->data()[0]+y*stride_a,complete->data()[0]+y*stride_b,bytes),
                        "Child-only panel repaint differs from a full native repaint");
            mouse(window, FL_PUSH, a.x() + 50, a.y() + 14);
            mouse(window, FL_DRAG, host->w() / 2, host->h() - 4);
            mouse(window, FL_RELEASE, host->w() / 2, host->h() - 4);
            require(a.side() == fltk_dock::Side::Bottom && !a.is_floating(),
                    "Title drag docks to a host edge");
            host->restore_layout(saved);
            Fl::check();
            auto *group = dynamic_cast<fltk_dock::Tabs *>(c.parent());
            require(group && group->children() == 2, "Both dock tabs remain registered");
            group->value(&c);
            Fl::check();
            const int tab_x = group->x() + group->w() / 2;
            mouse(window, FL_PUSH, tab_x, group->y() + 14);
            mouse(window, FL_DRAG, host->w() / 2, host->h() - 4);
            mouse(window, FL_RELEASE, host->w() / 2, host->h() - 4);
            require(c.parent() != b.parent() && c.side() == fltk_dock::Side::Bottom,
                    "Dragging a dock tab moves that panel out of its group");
            host->restore_layout(saved);
            Fl::check();
            auto *right_tabs = static_cast<fltk_dock::Tabs *>(b.parent());
            right_tabs->value(&b);
            Fl::check();
            const int arrow_x = right_tabs->x() + right_tabs->w() / 2 + 34;
            const int arrow_y = right_tabs->y() + right_tabs->h() / 2;
            mouse(window, FL_PUSH, a.x() + 50, a.y() + 14);
            mouse(window, FL_DRAG, arrow_x, arrow_y);
            if (argc > 1)
            {
                auto directory = std::filesystem::u8path(argv[1]);
                std::filesystem::create_directories(directory);
                // Let feedback settle through the real event loop before recording the guide artifact.
                const auto settled = std::chrono::steady_clock::now() + std::chrono::milliseconds(180);
                while (std::chrono::steady_clock::now() < settled)
                    Fl::wait(0.01);
                Fl_Image_Surface guides(window.w(), window.h());
                Fl_Surface_Device::push_current(&guides);
                guides.draw(&window);
                std::unique_ptr<Fl_RGB_Image> image(guides.image());
                Fl_Surface_Device::pop_current();
                require(fl_write_png((directory / "docking-guides.png").u8string().c_str(), image.get()) == 0,
                        "Docking arrows render artifact");
            }
            mouse(window, FL_RELEASE, arrow_x, arrow_y);
            require(a.side() == fltk_dock::Side::Right && a.x() > b.x() && b.parent() == c.parent(),
                    "Right arrow inserts outside an existing right tab group");
            auto reordered = host->save_layout();
            host->dock_beside(a, b, fltk_dock::Side::Left);
            require(a.x() < b.x(), "Left insertion puts a panel inside the right strip");
            host->restore_layout(reordered);
            require(a.x() > b.x(), "Snapshot restores reordered strips, not registration order");
            host->dock(c, fltk_dock::Side::Bottom);
            mouse(window, FL_PUSH, c.x() + 50, c.y() + 14);
            mouse(window, FL_DRAG, host->w() - 4, host->h() / 2);
            mouse(window, FL_RELEASE, host->w() - 4, host->h() / 2);
            require(c.x() > a.x() && c.x() > b.x(), "Outer edge inserts beyond all existing right strips");
            host->dock_beside(c, a, fltk_dock::Side::Left);
            require(c.x() < a.x(), "Individual panel can move to either side of another strip");
            host->dock(a, fltk_dock::Side::Bottom);
            host->dock_beside(c, a, fltk_dock::Side::Bottom);
            require(c.y() > a.y(), "Bottom insertion is ordered outside the bottom strip");
            host->dock_beside(c, a, fltk_dock::Side::Top);
            require(c.y() < a.y(), "Top insertion is ordered inside the bottom strip");
            host->restore_layout(saved);
            Fl::check();
            Fl_Image_Surface surface(window.w(), window.h());
            Fl_Surface_Device::push_current(&surface);
            surface.draw(&window);
            std::unique_ptr<Fl_RGB_Image> image(surface.image());
            Fl_Surface_Device::pop_current();
            if (argc > 1)
            {
                auto directory = std::filesystem::u8path(argv[1]);
                std::filesystem::create_directories(directory);
                require(fl_write_png((directory / "docking.png").u8string().c_str(), image.get()) == 0,
                        "Docking layout render artifact");
            }
            for (int i = 0; i < 5; ++i)
            {
                host->float_panel(c, 200 + i * 10, 150);
                host->open(c, false);
                host->open(c);
                host->tabify(c, b);
            }
            host->float_panel(c, 200, 150);
            // Close with feedback still animating; queued callbacks must not outlive their Host.
            mouse(window, FL_PUSH, a.x() + 50, a.y() + 14);
            mouse(window, FL_DRAG, host->w() - 4, host->h() / 2);
            window.hide();
            require(!c.window()->shown(), "Owner hide also hides floating windows");
        }
        const auto drained = std::chrono::steady_clock::now() + std::chrono::milliseconds(180);
        while (std::chrono::steady_clock::now() < drained)
            Fl::wait(0.01);
        require(destroyed == 4, "Host destroys docked and floating content exactly once");
        {
            Fl_Double_Window window(420,230,"Tab page top edge");
            auto* tabs=new TestTabs(10,10,400,210);
            auto* first=new Fl_Group(11,40,398,179,"First");
            first->box(FL_FLAT_BOX); first->color(fl_rgb_color(210,210,210));
            auto* red=new Fl_Box(12,41,390,3); red->box(FL_FLAT_BOX); red->color(fl_rgb_color(220,40,30));
            first->end();
            auto* second=new Fl_Group(11,40,398,179,"Second");
            second->box(FL_FLAT_BOX); second->color(fl_rgb_color(190,190,190));
            auto* blue=new Fl_Box(12,41,390,3); blue->box(FL_FLAT_BOX); blue->color(fl_rgb_color(30,70,220));
            second->end(); tabs->end(); window.end();
            tabs->selection_color(FL_WHITE);
            window.show(); Fl::check();
            // A colored native selection border used to erase/clip these first
            // page pixels. Check both page changes and a later resize/repaint.
            for(int step=0; step<3; ++step)
            {
                auto* page=step==1 ? second : first;
                auto* marker=step==1 ? blue : red;
                tabs->value(page);
                if(step==2) { tabs->resize(14,14,390,200); }
                tabs->redraw(); Fl::check();
                const int before_y=page->y();
                Fl_Image_Surface surface(window.w(),window.h());
                Fl_Surface_Device::push_current(&surface); surface.draw(&window);
                std::unique_ptr<Fl_RGB_Image> image(surface.image());
                Fl_Surface_Device::pop_current();
                require(image && image->d()>=3,"Page edge render exists");
                const int stride=image->ld() ? image->ld() : image->w()*image->d();
                const auto* pixel=reinterpret_cast<const unsigned char*>(image->data()[0])+marker->y()*stride+(marker->x()+15)*image->d();
                unsigned char r,g,b; Fl::get_color(marker->color(),r,g,b);
                require(pixel[0]==r && pixel[1]==g && pixel[2]==b,"Tab painting must not cover the page's first pixels with a selection band");
                require(page->y()==before_y && tabs->selection_color()==FL_WHITE,"Painting retains page geometry and caller-selected tab color");
                if(argc>1 && step==2)
                {
                    const auto path=std::filesystem::u8path(argv[1])/"tab-page-edge.png";
                    require(fl_write_png(path.u8string().c_str(),image.get())==0,"Page top edge render artifact");
                }
            }
            window.hide();
        }
        {
            Fl_Double_Window nested(700,400,"Nested tab input");
            auto *outer = new TestTabs(0,0,700,400);
            auto *page = new Fl_Group(1,30,698,369,"Query");
            auto *inner = new TestTabs(10,55,670,320);
            auto *options = new Fl_Group(11,85,668,289,"Execution plan");
            auto *check = new Fl_Check_Button(24,105,200,26,"ANALYZE");
            options->end();
            auto *messages=new Fl_Group(11,85,668,289,"Messages");
            auto *input=new Fl_Input(24,105,200,26); messages->end();
            inner->end(); page->end();
            auto *other=new Fl_Group(1,30,698,369,"Other query"); other->end();
            outer->end(); nested.end();
            nested.show(); Fl::check();
            for(int i=0;i<4;++i)
            {
                const int before=check->value();
                mouse(nested,FL_PUSH,check->x()+8,check->y()+12);
                mouse(nested,FL_RELEASE,check->x()+8,check->y()+12);
                require(check->value()!=before,"Nested tab body forwards native checkbox presses/releases");
            }
            Fl::e_x=inner->x()+18; Fl::e_y=inner->y()+12;
            for(int dx : {0,-1,1,0})
            {
                Fl::e_dx=dx; Fl::e_dy=1;
                Fl::handle(FL_MOUSEWHEEL,&nested);
                require(inner->offset()==0,"Fitting nested tabs cannot move right on wheel events");
            }
            Fl::e_dx=Fl::e_dy=0;
            // A native child consumes release directly, so its tab ancestors may
            // see the next press without ever seeing the previous release.
            for(int i=0;i<4;++i)
            {
                mouse(nested,FL_PUSH,check->x()+8,check->y()+12);
                mouse(nested,FL_RELEASE,check->x()+8,check->y()+12);
                const int mx=inner->center(*messages),my=inner->y()+14;
                mouse(nested,FL_PUSH,mx,my); mouse(nested,FL_RELEASE,mx,my);
                require(inner->value()==messages,"One tab click after child input must select the other nested page");
                mouse(nested,FL_PUSH,input->x()+20,input->y()+12);
                mouse(nested,FL_RELEASE,input->x()+20,input->y()+12);
                const int ox=outer->center(*other),oy=outer->y()+14;
                mouse(nested,FL_PUSH,ox,oy); mouse(nested,FL_RELEASE,ox,oy);
                require(outer->value()==other,"One document tab click after nested input must select the other document");
                const int px=outer->center(*page);
                mouse(nested,FL_PUSH,px,oy); mouse(nested,FL_RELEASE,px,oy);
                require(outer->value()==page,"One click returns to the previous document");
                const int cx=inner->center(*options);
                mouse(nested,FL_PUSH,cx,my); mouse(nested,FL_RELEASE,cx,my);
                require(inner->value()==options,"One click returns to the previous nested page");
            }
            nested.hide();
        }
        std::cout << "Docking contracts passed\n";
    }
    catch (const std::exception &error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
