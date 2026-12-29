'use strict'

const subject = /^[a-z][a-z0-9-]*(?:\([^()\r\n]+\))?(!)?: \S.*$/
const trailer = /^([A-Za-z0-9-]+|BREAKING CHANGE)(?:: | #)\S/
const signOff = /^Signed-off-by: [^<>\s][^<>]* <[^\s<>@]+@[^\s<>@]+>$/

// Values continue until another trailer starts. A sign-off is always one line.
function trailerKeys(lines) {
  const keys = []
  for (const line of lines) {
    const match = trailer.exec(line)
    if (/^Signed-off-by$/i.test(match?.[1]) && !signOff.test(line)) return []
    if (match) keys.push(match[1])
    else if (!keys.length || keys.at(-1) === 'Signed-off-by') return []
  }
  return keys
}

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
  const footer = trailerKeys(lines.slice(start))
  if (!footer.includes('Signed-off-by')) {
    return 'The sign-off must be in the final trailer block.'
  }

  // git commit -s may separate the signature from multi-paragraph values.
  // Before that block, only explicit changes and references establish a
  // footer boundary. Prose such as "Example: trailer syntax" is ambiguous.
  let breaking = footer.includes('BREAKING CHANGE')
  let references = false
  for (let i = 2; i < start && !breaking; i++) {
    const first = lines[i - 1] === ''
    if (first) references = /^(?:Refs: |[A-Za-z0-9-]+ #)\S/.test(lines[i])
    breaking = (first || references) && /^BREAKING CHANGE: \S/.test(lines[i])
  }
  if (Boolean(match[1]) !== breaking) return 'Use ! and a BREAKING CHANGE footer together.'
  return null
}
