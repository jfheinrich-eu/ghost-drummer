'use strict'

const subject = /^[a-z][a-z0-9-]*(?:\([^()\r\n]+\))?(!)?: \S.*$/
const trailer = /^(?:[A-Za-z0-9-]+|BREAKING CHANGE): \S/
const signOff = /^Signed-off-by: [^<>\s][^<>]* <[^\s<>@]+@[^\s<>@]+>$/

// Accept either a single trailer block or a breaking-change footer
// followed by a separate sign-off paragraph from git commit -s.
module.exports = function validate(message) {
  const lines = message.replace(/\r\n/g, '\n').trimEnd().split('\n')
  const match = subject.exec(lines[0])
  if (!match || lines[0].endsWith('.')) return 'Invalid Conventional Commit subject.'
  if (lines[1] !== '') return 'Separate the subject and footer with a blank line.'

  const signatures = lines.filter(line => /^Signed-off-by:/i.test(line))
  if (signatures.length !== 1 || !signOff.test(signatures[0])) {
    return 'Expected exactly one Signed-off-by: Name <email> trailer.'
  }

  const start = lines.lastIndexOf('') + 1
  const footer = lines.slice(start)
  if (!footer.includes(signatures[0]) || !footer.every(line => trailer.test(line))) {
    return 'The sign-off must be in the final trailer block.'
  }

  const previous = lines.slice(0, start - 1)
  const paragraph = previous.slice(previous.lastIndexOf('') + 1)
  const breaking = footer.some(line => line.startsWith('BREAKING CHANGE: ')) ||
    /^BREAKING CHANGE: \S/.test(paragraph[0] ?? '')
  if (Boolean(match[1]) !== breaking) return 'Use ! and a BREAKING CHANGE footer together.'
  return null
}
