# DealHunt

DealHunt is a Qt/C++ desktop application for monitoring OLX listings, scoring deals, tracking price changes, and sending high-value offers to Discord and Google Sheets.

---

# Description

DealHunt is a desktop application written in C++/Qt that automatically monitors OLX listings and helps identify the best deals.

The program allows users to create custom scrapers with individual configurations including URLs, scoring thresholds, keywords, price filters, location filters, and Discord webhook integration.

The application analyzes listings and assigns a score based on multiple factors such as price relative to median, listing description quality, details, seller account age, and distance from a selected location.

High-value deals can be automatically sent to Discord and exported to Google Sheets via an HTTP endpoint. The system also stores local history, tracks price changes, detects known listings, and allows users to mark offers as favorite or ignored.

The application also includes a MySQL-based authentication system for user login and access control.

---

# Features

- Automatic OLX listing scraping
- Multiple independent scraper configurations
- Advanced scoring system for deals
- Price analysis based on median values
- Discord webhook notifications
- Google Sheets export / sync via HTTP endpoint
- Local JSON storage for offers and configurations
- MySQL database login system
- Price history tracking
- Favorite and ignored listings system
- Periodic scan system (small, medium, deep scans)
- Dashboard, offer panel, scraper management, and settings
- Fully desktop-based Qt Widgets application

---

# Technologies Used

- C++17
- Qt 6
- Qt Widgets
- Qt Network
- Qt SQL
- MySQL
- JSON storage
- Discord Webhooks
- Google Sheets integration (HTTP API)

---

# Screenshots

## Login Screen
![Login Screen](screenshots/login.png)

## Main Dashboard
![Main Dashboard](screenshots/main.png)

## Offers Panel
![Offers Panel](screenshots/offers.png)

## Scraper List
![Scraper List](screenshots/scrapers.png)

## Add Scraper
![Add Scraper](screenshots/add_scraper.png)

## Settings
![Settings](screenshots/settings.png)

---

# Project Status

Actively developed desktop tool.
