/**
 * DAA Portfolio (26ECSC202) — Interactive UI Behaviors
 * Author: Rohan Chivate (USN: 01fe25BCS149, Roll No: 239)
 */

document.addEventListener("DOMContentLoaded", () => {
  initTopicsDropdown();
  initCopyButtons();
  initPartSwitcher();
  initScrollSpy();
  initDarkCharts();
});

function initDarkCharts() {
  if (typeof Chart === "undefined" || !Chart.instances) return;
  Object.values(Chart.instances).forEach((chart) => {
    if (chart.options.plugins?.legend?.labels) {
      chart.options.plugins.legend.labels.color = "#b6c2cf";
    } else if (chart.options.plugins?.legend) {
      chart.options.plugins.legend.labels = { color: "#b6c2cf" };
    }
    ["x", "y"].forEach((axis) => {
      const scale = chart.options.scales?.[axis];
      if (!scale) return;
      scale.ticks = { ...(scale.ticks || {}), color: "#8b98a5" };
      scale.grid = { ...(scale.grid || {}), color: "#26313d" };
      if (scale.title) scale.title.color = "#b6c2cf";
    });
    chart.update();
  });
}

/* --------------------------------------------------------------------------
   1. Topics Dropdown Menu (Keyboard + Click Accessible)
   -------------------------------------------------------------------------- */
function initTopicsDropdown() {
  const trigger = document.querySelector(".dropdown-trigger");
  const menu = document.querySelector(".dropdown-menu");
  if (!trigger || !menu) return;

  const setOpen = (isOpen) => {
    menu.classList.toggle("open", isOpen);
    trigger.setAttribute("aria-expanded", String(isOpen));
  };

  trigger.addEventListener("click", (e) => {
    e.stopPropagation();
    setOpen(!menu.classList.contains("open"));
  });

  document.addEventListener("click", (e) => {
    if (!menu.contains(e.target) && e.target !== trigger) {
      setOpen(false);
    }
  });

  document.addEventListener("keydown", (e) => {
    if (e.key === "Escape" && menu.classList.contains("open")) {
      setOpen(false);
      trigger.focus();
    }
  });
}

/* --------------------------------------------------------------------------
   2. Copy Code Buttons
   -------------------------------------------------------------------------- */
function initCopyButtons() {
  const buttons = document.querySelectorAll(".copy-btn");
  buttons.forEach((btn) => {
    btn.addEventListener("click", async () => {
      const container = btn.closest(".code-container");
      const codeEl = container ? container.querySelector("pre code") : null;
      if (!codeEl) return;

      const text = codeEl.innerText;
      try {
        await navigator.clipboard.writeText(text);
        showCopiedState(btn);
      } catch {
        // Fallback for file:// or restricted clipboard contexts
        const textarea = document.createElement("textarea");
        textarea.value = text;
        textarea.style.position = "fixed";
        textarea.style.opacity = "0";
        document.body.appendChild(textarea);
        textarea.select();
        document.execCommand("copy");
        document.body.removeChild(textarea);
        showCopiedState(btn);
      }
    });
  });
}

function showCopiedState(btn) {
  const original = btn.textContent;
  btn.textContent = "Copied!";
  btn.classList.add("copied");
  setTimeout(() => {
    btn.textContent = original;
    btn.classList.remove("copied");
  }, 1800);
}

/* --------------------------------------------------------------------------
   3. Segmented Theory / Lab / Show All Switcher
   -------------------------------------------------------------------------- */
function initPartSwitcher() {
  const buttons = document.querySelectorAll(".switch-btn");
  const theoryPart = document.getElementById("part-a-theory");
  const labPart = document.getElementById("part-b-lab");
  if (!buttons.length || !theoryPart || !labPart) return;

  const setView = (mode) => {
    buttons.forEach((b) => {
      const isMatch = b.dataset.view === mode;
      b.classList.toggle("active", isMatch);
      b.setAttribute("aria-pressed", String(isMatch));
    });

    if (mode === "theory") {
      theoryPart.classList.remove("is-hidden");
      labPart.classList.add("is-hidden");
    } else if (mode === "lab") {
      theoryPart.classList.add("is-hidden");
      labPart.classList.remove("is-hidden");
    } else {
      theoryPart.classList.remove("is-hidden");
      labPart.classList.remove("is-hidden");
    }
    syncTocVisibility();
  };

  buttons.forEach((btn) => {
    btn.addEventListener("click", () => setView(btn.dataset.view));
  });

  // Top-right navbar Theory / Lab links
  document.querySelectorAll(".nav-theory-link").forEach((link) => {
    link.addEventListener("click", (e) => {
      e.preventDefault();
      setView("theory");
      theoryPart.scrollIntoView({ behavior: "smooth" });
    });
  });

  document.querySelectorAll(".nav-lab-link").forEach((link) => {
    link.addEventListener("click", (e) => {
      e.preventDefault();
      setView("lab");
      labPart.scrollIntoView({ behavior: "smooth" });
    });
  });

  if (window.location.hash === "#part-b-lab") {
    setView("lab");
  } else if (window.location.hash === "#part-a-theory") {
    setView("theory");
  }
}

function syncTocVisibility() {
  const tocLinks = document.querySelectorAll(".toc-link, .toc-mobile a");
  tocLinks.forEach((link) => {
    const targetId = link.getAttribute("href")?.replace("#", "");
    if (!targetId) return;
    const targetEl = document.getElementById(targetId);
    const parentLi = link.closest("li");
    if (!targetEl || !parentLi) return;
    const hiddenParent = targetEl.closest(".is-hidden");
    parentLi.classList.toggle("is-hidden", Boolean(hiddenParent));
  });
}

/* --------------------------------------------------------------------------
   4. "On This Page" Scroll-Spy Highlighting
   -------------------------------------------------------------------------- */
function initScrollSpy() {
  const tocLinks = Array.from(document.querySelectorAll(".toc-link"));
  if (!tocLinks.length) return;

  const headings = tocLinks
    .map((link) => {
      const id = link.getAttribute("href")?.slice(1);
      return id ? document.getElementById(id) : null;
    })
    .filter(Boolean);

  if (!headings.length) return;

  const observer = new IntersectionObserver(
    (entries) => {
      entries.forEach((entry) => {
        if (entry.isIntersecting) {
          const id = entry.target.id;
          tocLinks.forEach((link) => {
            link.classList.toggle("active", link.getAttribute("href") === `#${id}`);
          });
        }
      });
    },
    { rootMargin: "-20% 0px -70% 0px", threshold: 0 }
  );

  headings.forEach((h) => observer.observe(h));
}
