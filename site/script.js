
/* =========================================
   HFXSYSTEM V2 ULTRA
   WEBSITE INTERACTIONS
   Developed by HyperForgeX
========================================= */

"use strict";

/* =========================================
   DOM ELEMENTS
========================================= */

const mobileMenu = document.getElementById("mobileMenu");
const navLinks = document.getElementById("navLinks");

/* =========================================
   MOBILE NAVIGATION
========================================= */

function toggleMenu() {
    if (!navLinks) return;

    const isOpen = navLinks.classList.toggle("open");

    if (mobileMenu) {
        mobileMenu.setAttribute(
            "aria-expanded",
            String(isOpen)
        );

        mobileMenu.innerHTML = isOpen
            ? '<i data-lucide="x"></i>'
            : '<i data-lucide="menu"></i>';

        refreshIcons();
    }
}

function closeMenu() {
    if (!navLinks) return;

    navLinks.classList.remove("open");

    if (mobileMenu) {
        mobileMenu.setAttribute("aria-expanded", "false");
        mobileMenu.innerHTML = '<i data-lucide="menu"></i>';
        refreshIcons();
    }
}

if (mobileMenu) {
    mobileMenu.setAttribute("aria-expanded", "false");

    mobileMenu.addEventListener("click", toggleMenu);
}

if (navLinks) {
    navLinks.querySelectorAll("a").forEach(link => {
        link.addEventListener("click", closeMenu);
    });
}

/* Close menu when clicking outside */

document.addEventListener("click", event => {
    if (!navLinks || !mobileMenu) return;

    const clickedInside =
        navLinks.contains(event.target) ||
        mobileMenu.contains(event.target);

    if (!clickedInside) {
        closeMenu();
    }
});

/* Close mobile menu using Escape */

document.addEventListener("keydown", event => {
    if (event.key === "Escape") {
        closeMenu();
    }
});

/* =========================================
   CURRENT PAGE DETECTION
========================================= */

function getCurrentPage() {
    const path = window.location.pathname;

    const page = path
        .split("/")
        .filter(Boolean)
        .pop();

    return page || "index.html";
}

function highlightCurrentPage() {
    const currentPage = getCurrentPage();

    document.querySelectorAll(".nav-links a").forEach(link => {
        const href = link.getAttribute("href");

        if (!href) return;

        const linkPage = href.split("/").pop();

        link.classList.toggle(
            "active",
            linkPage === currentPage
        );
    });
}

/* =========================================
   LUCIDE ICON INITIALIZATION
========================================= */

function refreshIcons() {
    if (typeof lucide !== "undefined") {
        lucide.createIcons();
    }
}

function initializeIcons() {
    refreshIcons();
}

/* =========================================
   DYNAMIC COPYRIGHT YEAR
========================================= */

function updateCopyright() {
    const year = document.getElementById("year");

    if (year) {
        year.textContent = new Date().getFullYear();
    }
}

/* =========================================
   SCROLL REVEAL ANIMATION
========================================= */

function initializeScrollReveal() {
    const elements = document.querySelectorAll(
        ".overview-card, .why-item, .feature, .install-banner, .docs-box"
    );

    if (!("IntersectionObserver" in window)) {
        elements.forEach(element => {
            element.classList.add("revealed");
        });
        return;
    }

    const observer = new IntersectionObserver(
        (entries, observerInstance) => {

            entries.forEach(entry => {

                if (entry.isIntersecting) {

                    entry.target.classList.add("revealed");

                    observerInstance.unobserve(entry.target);
                }

            });

        },
        {
            threshold: 0.12,
            rootMargin: "0px 0px -35px 0px"
        }
    );

    elements.forEach(element => {
        element.classList.add("reveal-element");
        observer.observe(element);
    });
}

/* =========================================
   NAVBAR SCROLL EFFECT
========================================= */

function initializeNavbar() {
    const navbar = document.querySelector(".navbar");

    if (!navbar) return;

    function updateNavbar() {
        navbar.classList.toggle(
            "scrolled",
            window.scrollY > 30
        );
    }

    window.addEventListener(
        "scroll",
        updateNavbar,
        { passive: true }
    );

    updateNavbar();
}

/* =========================================
   INTERNAL LINK HANDLING
========================================= */

function initializeInternalLinks() {
    document.querySelectorAll('a[href^="#"]').forEach(link => {

        link.addEventListener("click", event => {

            const targetID = link.getAttribute("href");

            if (!targetID || targetID === "#") return;

            const target = document.querySelector(targetID);

            if (target) {
                event.preventDefault();

                target.scrollIntoView({
                    behavior: "smooth",
                    block: "start"
                });
            }

        });

    });
}

/* =========================================
   EXTERNAL LINK SAFETY
========================================= */

function initializeExternalLinks() {
    document.querySelectorAll('a[target="_blank"]').forEach(link => {
        link.setAttribute("rel", "noopener noreferrer");
    });
}

/* =========================================
   INITIALIZATION
========================================= */

document.addEventListener("DOMContentLoaded", () => {

    highlightCurrentPage();

    initializeIcons();

    updateCopyright();

    initializeScrollReveal();

    initializeNavbar();

    initializeInternalLinks();

    initializeExternalLinks();

    console.log(
        "%c HFXSystem V2 ULTRA ",
        "background:#39ff88;color:#071009;font-weight:bold;padding:8px;"
    );

    console.log(
        "%c Developed by HyperForgeX ",
        "color:#39ff88;font-weight:bold;"
    );

});
