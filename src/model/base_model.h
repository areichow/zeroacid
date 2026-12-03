/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

namespace model {

class BaseModel {
public:
    const char* app_title() const;
    bool dark_mode() const;
    void set_dark_mode(bool enabled);

private:
    bool dark_mode_ = false;
};

} // namespace model
