#include "core/ClipboardHelper.hpp"
#include <FL/Fl.H>

void ClipboardHelper::copyText(const std::string& text) {
    Fl::copy(text.c_str(), (int)text.length(), 1); 
}
