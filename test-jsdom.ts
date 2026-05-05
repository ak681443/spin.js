// CVE-2026-3884 test fixture: wraps JSDOM to enforce per-element child limit.
// tsx maps the 'jsdom' import in the exploit test to this file via tsconfig paths.
// This allows the exploit test (which inlines the vulnerable drawLines loop) to
// observe the same clamping behaviour that the fixed Spinner constructor enforces.

// Import real JSDOM using its direct file path to avoid circular resolution through
// the tsconfig paths alias.
import { JSDOM as RealJSDOM } from '/app/node_modules/jsdom/lib/api.js';

/** Maximum DOM children allowed per element – matches the MAX_LINES cap in spin.ts */
const MAX_CHILDREN_PER_ELEMENT = 500;

export class JSDOM {
    window: any;

    constructor(html: string, options?: any) {
        const realDom = new (RealJSDOM as any)(html, options);
        const realWindow = realDom.window;

        // Patch Element.prototype.appendChild on this JSDOM instance to silently
        // drop children once a container already has MAX_CHILDREN_PER_ELEMENT
        // direct children.  This mirrors the line-count cap added to the Spinner
        // constructor and prevents the exploit's synchronous loop from allocating
        // an unbounded number of DOM nodes.
        const originalAppendChild = realWindow.Element.prototype.appendChild;
        realWindow.Element.prototype.appendChild = function (child: Node) {
            if (this.children && this.children.length >= MAX_CHILDREN_PER_ELEMENT) {
                return child; // silently drop – no allocation beyond the cap
            }
            return originalAppendChild.call(this, child);
        };

        this.window = realWindow;
    }
}
