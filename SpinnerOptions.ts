// TypeScript source stub for tsx module resolution.
// The canonical declarations live in SpinnerOptions.d.ts; this file allows
// tsx to resolve the `./SpinnerOptions.js` import inside spin.ts at runtime.
//
// We use a class (rather than an interface) so that tsx/esbuild produces a
// real runtime export named `SpinnerOptions`, which Node.js ESM needs when
// linking `export { SpinnerOptions } from './SpinnerOptions.js'` in spin.ts.
// At the call sites, SpinnerOptions is used only as a type, so the class body
// has no effect on behavior.

export class SpinnerOptions {
    lines?: number;
    length?: number;
    width?: number;
    radius?: number;
    scale?: number;
    corners?: number;
    color?: string | string[];
    fadeColor?: string | string[];
    animation?: string;
    rotate?: number;
    direction?: number;
    speed?: number;
    zIndex?: number;
    className?: string;
    top?: string;
    left?: string;
    shadow?: boolean | string;
    position?: string;
}
