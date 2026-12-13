# Contribution guidelines

## Basic guidelines

### Use of generative AI is banned

Generative AI uses training data [based on plagiarism and piracy](https://web.archive.org/web/20250000000000*/https://www.theatlantic.com/technology/archive/2025/03/libgen-meta-openai/682093/), has [significant environmental costs associated with it](https://doi.org/10.21428/e4baedd9.9070dfe7), and [generates fundamentally insecure code](https://doi.org/10.1007/s10664-024-10590-1). GenAI is not ethically built, ethical to use, nor safe to use for programming applications. When caught, you will be permanently banned from contributing to the project, and any prior contributions will be checked and potentially reverted. Any and all contributions you've made cannot be trusted if AI slop machines were involved.

### Development contributions

#### Update the changelog

Add whatever changes you made to `docs/changelogs/unreleased.md`. The contents of this file are moved to an appropriately versioned file when the changes are released.

The changelog is divided into two sections: API changes and language changes. API changes are exclusively meant for the C++ API, and therefore describe changes that affect developers who work on an iris integration. The language changes section contains changes that affect userse writing iris templates. Both sections contain the same set of sub-headers describing the change types.

There's no exact science to what to write in the changelog, but note that it is meant to communicate changes to the users. If you want some inspiration, take a look at some of the other changelogs. The general structure in terms of headers used across most changelogs is:

* Migration guide (if and only if the version has breaking or very recommended changes)
* Added
* Changed
* Fixed
* Removed
